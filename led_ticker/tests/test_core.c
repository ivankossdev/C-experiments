#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include "display.h"
#include "font.h"
#include "utf8.h"

static int failures = 0;

#define CHECK(condition) \
    do { \
        if(!(condition)){ \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
            failures++; \
        } \
    } while(0)

static void ExpectDecode(const char *text, int expected_length, uint32_t expected_codepoint){
    uint32_t codepoint = 0;
    int length = Utf8Decode(text, &codepoint);
    CHECK(length == expected_length);
    if(expected_length > 0) CHECK(codepoint == expected_codepoint);
}

/* Прогоняет полный тикер, не засоряя вывод теста кадрами. */
static int RunTickerSilently(void){
    int saved_stdout = dup(STDOUT_FILENO);
    int null_fd = open("/dev/null", O_WRONLY);

    if(saved_stdout < 0 || null_fd < 0){
        if(saved_stdout >= 0) close(saved_stdout);
        if(null_fd >= 0) close(null_fd);
        return 0;
    }
    if(dup2(null_fd, STDOUT_FILENO) < 0){
        close(null_fd);
        close(saved_stdout);
        return 0;
    }
    close(null_fd);

    ClearDisplay();
    ShiftLongString("Hi ё", 0);
    fflush(stdout);

    if(dup2(saved_stdout, STDOUT_FILENO) < 0){
        close(saved_stdout);
        return 0;
    }
    close(saved_stdout);

    int empty = 1;
    for(int i = 0; i < SIZE; i++){
        if(displayNew[i] != 0) empty = 0;
    }
    return empty;
}

int main(void){
    ExpectDecode("A", 1, 0x41);
    ExpectDecode("Ж", 2, 0x416);
    ExpectDecode("ё", 2, 0x451);
    ExpectDecode("€", 3, 0x20AC);
    ExpectDecode("🙂", 4, 0x1F642);
    ExpectDecode("\xC0\x80", -1, 0);
    ExpectDecode("\xED\xA0\x80", -1, 0);
    ExpectDecode("\xE2\x82", -1, 0);
    ExpectDecode("\xFF", -1, 0);
    ExpectDecode("\xF4\x90\x80\x80", -1, 0);
    ExpectDecode("", 0, 0);
    ExpectDecode(NULL, -1, 0);

    const unsigned char *glyph = GetGlyph('A');
    CHECK(glyph != NULL);
    CHECK(glyph[0] == 0x0e);
    CHECK(GetWidthShapeSegment(glyph) == 5);
    CHECK(GetWidthShapeSegment(NULL) == 0);
    CHECK(GetGlyph(0x416)[0] == 0x15);
    CHECK(GetGlyph(0x401)[0] == 0x0a);
    CHECK(GetGlyph(0x451)[0] == 0x0a);
    CHECK(GetGlyph(0x401) != GetGlyph(0x415));
    CHECK(GetGlyph(0x451) != GetGlyph(0x435));
    CHECK(GetWidthShapeSegment(GetGlyph(' ')) == BLANK_GLYPH_WIDTH);
    CHECK(BLANK_GLYPH_WIDTH == 4);
    CHECK(GetWidthShapeSegment(GetGlyph(0x20AC)) == BLANK_GLYPH_WIDTH);
    CHECK(GetWidthShapeSegment(GetGlyph(0x1F642)) == BLANK_GLYPH_WIDTH);

    ClearDisplay();
    TCrd outside_left = { -1, 0 };
    TCrd outside_right = { DISPLAY_WIDTH, 0 };
    TCrd outside_bottom = { 0, DISPLAY_HEIGHT };
    InsertDotToDisplay(&outside_left, true);
    InsertDotToDisplay(&outside_right, true);
    InsertDotToDisplay(&outside_bottom, true);
    CHECK(displayNew[0] == 0);
    CHECK(displayNew[SIZE - 1] == 0);

    TCrd left_top = { 0, 0 };
    InsertDotToDisplay(&left_top, true);
    CHECK(displayNew[0] == 0x80);
    TCrd right_bottom = { DISPLAY_WIDTH - 1, DISPLAY_HEIGHT - 1 };
    InsertDotToDisplay(&right_bottom, true);
    CHECK(displayNew[SIZE - 1] == 0x01);

    ClearDisplay();
    displayNew[1] = 0x80;
    ShiftLeftOneBit();
    CHECK(displayNew[0] == 0x01);
    CHECK(displayNew[1] == 0x00);

    ClearDisplay();
    displayNew[4] = 0x80;
    ShiftLeftOneBit();
    CHECK(displayNew[4] == 0x00);
    CHECK(displayNew[0] == 0x00);

    ClearDisplay();
    displayNew[0] = 0x01;
    ShiftLeftOneBit();
    CHECK(displayNew[0] == 0x02);

    ClearDisplay();
    displayNew[0] = 0x80;
    ShiftLeftOneBit();
    CHECK(displayNew[0] == 0x00);

    CHECK(RunTickerSilently());

    if(failures == 0){
        printf("All core tests passed\n");
        return 0;
    }
    printf("%d core test(s) failed\n", failures);
    return 1;
}
