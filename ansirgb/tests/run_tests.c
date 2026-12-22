/*
 * Минимальный набор тестов для ansirgb.
 *
 * src/fire.c и src/render.c включаются напрямую, чтобы проверить внутреннюю
 * line_blur(); production-код при этом не меняется.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/fire.c"
#include "../src/render.c"

#define SNAPSHOT_PATH "tests/snapshot_frame.bin"
#define SNAPSHOT_WIDTH 8
#define SNAPSHOT_HEIGHT 3
#define SNAPSHOT_SEED UINT64_C(123456789)
#define SNAPSHOT_STEPS 5

static int checks;
static int failures;

#define CHECK(cond) do { \
    checks++; \
    if (!(cond)) { \
        failures++; \
        fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

#define FAIL(...) do { \
    checks++; \
    failures++; \
    fprintf(stderr, "%s:%d: ", __FILE__, __LINE__); \
    fprintf(stderr, __VA_ARGS__); \
    fprintf(stderr, "\n"); \
} while (0)

static void test_line_blur_zero(void) {
    unsigned char cells[32];
    memset(cells, 0, sizeof cells);
    line_blur(cells, 0, 1, 32);
    for (int i = 0; i < 32; i++)
        CHECK(cells[i] == 0);
}

static void test_line_blur_impulse(void) {
    unsigned char cells[8];
    const unsigned char expected_middle[8] = {0, 0, 0, 85, 85, 85, 0, 0};
    const unsigned char expected_left[8] = {85, 85, 0, 0, 0, 0, 0, 0};
    const unsigned char expected_right[8] = {0, 0, 0, 0, 0, 0, 85, 85};

    memset(cells, 0, sizeof cells);
    cells[4] = 255;
    line_blur(cells, 0, 1, 8);
    CHECK(memcmp(cells, expected_middle, sizeof cells) == 0);

    memset(cells, 0, sizeof cells);
    cells[0] = 255;
    line_blur(cells, 0, 1, 8);
    CHECK(memcmp(cells, expected_left, sizeof cells) == 0);

    memset(cells, 0, sizeof cells);
    cells[7] = 255;
    line_blur(cells, 0, 1, 8);
    CHECK(memcmp(cells, expected_right, sizeof cells) == 0);
}

static void test_line_blur_long_stride(void) {
    enum { N = 300, STRIDE = 2, OFFSET = 3 };
    unsigned char cells[OFFSET + N * STRIDE + 8];
    unsigned char orig[N];

    memset(cells, 0xA5, sizeof cells);
    for (int i = 0; i < N; i++) {
        orig[i] = (unsigned char)((i * 37 + 11) % 256);
        cells[OFFSET + i * STRIDE] = orig[i];
    }

    line_blur(cells, OFFSET, STRIDE, N);

    for (int i = 0; i < N; i++) {
        int left = i > 0 ? orig[i - 1] : 0;
        int center = orig[i];
        int right = i + 1 < N ? orig[i + 1] : 0;
        unsigned char expected = (unsigned char)((left + center + right) / 3);
        CHECK(cells[OFFSET + i * STRIDE] == expected);
    }
    CHECK(cells[OFFSET - 1] == 0xA5);
    CHECK(cells[OFFSET + N * STRIDE] == 0xA5);
}

static void test_fire_resize(void) {
    Fire fire;
    if (fire_init(&fire, 3, 2) != 0) {
        FAIL("fire_init failed");
        return;
    }
    for (int i = 0; i < 6; i++)
        fire.cells[i] = (unsigned char)(i + 1);

    if (fire_resize(&fire, 4, 3) != 0) {
        FAIL("fire_resize failed");
        fire_free(&fire);
        return;
    }

    CHECK(fire.width == 4);
    CHECK(fire.height == 3);
    for (int j = 0; j < 2; j++) {
        for (int i = 0; i < 3; i++)
            CHECK(fire.cells[j * 4 + i] == (unsigned char)(j * 3 + i + 1));
    }
    CHECK(fire.cells[3] == 0);
    for (int i = 0; i < 4; i++)
        CHECK(fire.cells[2 * 4 + i] == 0);
    fire_free(&fire);
}

static void test_fire_step_zero(void) {
    Fire fire;
    if (fire_init(&fire, 8, 4) != 0) {
        FAIL("fire_init failed");
        return;
    }
    memset(fire.cells, 0, (size_t)fire.width * (size_t)fire.height);

    Rng rng;
    rng_seed(&rng, UINT64_C(1234));
    fire_step(&fire, &rng);

    int bottom = fire.width * (fire.height - 1);
    for (int i = 0; i < bottom; i++)
        CHECK(fire.cells[i] == 0);
    for (int i = bottom; i < bottom + fire.width; i++)
        CHECK(fire.cells[i] >= 15);
    fire_free(&fire);
}

static void test_fire_step_extremes(void) {
    Fire fire;
    if (fire_init(&fire, 9, 5) != 0) {
        FAIL("fire_init failed");
        return;
    }
    for (int i = 0; i < 9 * 5; i++) {
        if (i % 3 == 0)
            fire.cells[i] = 0;
        else if (i % 3 == 1)
            fire.cells[i] = 16;
        else
            fire.cells[i] = 255;
    }

    Rng rng;
    rng_seed(&rng, UINT64_C(987654321));
    int bottom = fire.width * (fire.height - 1);
    for (int step = 0; step < 20; step++) {
        fire_step(&fire, &rng);
        for (int i = bottom; i < bottom + fire.width; i++)
            CHECK(fire.cells[i] >= 15);
    }
    fire_free(&fire);
}

static int make_snapshot_frame(FrameBuffer *buffer, size_t *frame_len) {
    Fire fire;
    if (fire_init(&fire, SNAPSHOT_WIDTH, SNAPSHOT_HEIGHT) != 0)
        return -1;
    Rng rng;
    rng_seed(&rng, SNAPSHOT_SEED);
    for (int i = 0; i < SNAPSHOT_STEPS; i++)
        fire_step(&fire, &rng);
    Renderer renderer;
    renderer_init(&renderer);
    int result = render_frame(&renderer, &fire, buffer, frame_len);
    fire_free(&fire);
    return result;
}

static int write_snapshot(void) {
    FrameBuffer buffer = {0};
    size_t frame_len = 0;
    if (make_snapshot_frame(&buffer, &frame_len) != 0) {
        fprintf(stderr, "failed to build snapshot frame\n");
        render_buffer_free(&buffer);
        return 1;
    }
    FILE *file = fopen(SNAPSHOT_PATH, "wb");
    if (file == NULL) {
        perror(SNAPSHOT_PATH);
        render_buffer_free(&buffer);
        return 1;
    }
    size_t written = fwrite(buffer.data, 1, frame_len, file);
    int close_status = fclose(file);
    render_buffer_free(&buffer);
    if (written != frame_len || close_status != 0) {
        fprintf(stderr, "failed to write snapshot\n");
        return 1;
    }
    printf("updated %s (%zu bytes)\n", SNAPSHOT_PATH, frame_len);
    return 0;
}

static void test_snapshot_frame(void) {
    FrameBuffer buffer = {0};
    size_t frame_len = 0;
    if (make_snapshot_frame(&buffer, &frame_len) != 0) {
        FAIL("snapshot frame generation failed");
        render_buffer_free(&buffer);
        return;
    }

    FILE *file = fopen(SNAPSHOT_PATH, "rb");
    if (file == NULL) {
        perror(SNAPSHOT_PATH);
        FAIL("snapshot file is missing");
        render_buffer_free(&buffer);
        return;
    }
    if (fseek(file, 0, SEEK_END) != 0) {
        FAIL("cannot seek snapshot");
        fclose(file);
        render_buffer_free(&buffer);
        return;
    }
    long file_size = ftell(file);
    rewind(file);
    if (file_size < 0) {
        FAIL("cannot determine snapshot size");
        fclose(file);
        render_buffer_free(&buffer);
        return;
    }
    if ((size_t)file_size != frame_len) {
        FAIL("snapshot size mismatch: file=%ld, frame=%zu", file_size, frame_len);
        fclose(file);
        render_buffer_free(&buffer);
        return;
    }

    unsigned char *expected = malloc(frame_len == 0 ? 1 : frame_len);
    if (expected == NULL) {
        FAIL("out of memory reading snapshot");
        fclose(file);
        render_buffer_free(&buffer);
        return;
    }
    size_t read = fread(expected, 1, frame_len, file);
    fclose(file);
    if (read != frame_len) {
        FAIL("short read from snapshot");
    } else if (memcmp(expected, buffer.data, frame_len) != 0) {
        FAIL("snapshot frame bytes differ");
    } else {
        checks++;
    }
    free(expected);
    render_buffer_free(&buffer);
}

int main(int argc, char **argv) {
    if (argc > 1) {
        if (argc == 2 && strcmp(argv[1], "--update-snapshot") == 0)
            return write_snapshot();
        fprintf(stderr, "usage: %s [--update-snapshot]\n", argv[0]);
        return 2;
    }

    test_line_blur_zero();
    test_line_blur_impulse();
    test_line_blur_long_stride();
    test_fire_resize();
    test_fire_step_zero();
    test_fire_step_extremes();
    test_snapshot_frame();

    if (failures == 0) {
        printf("all tests passed (%d checks)\n", checks);
        return 0;
    }
    printf("%d of %d checks failed\n", failures, checks);
    return 1;
}
