#include "render.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "frame.h"

static double DbToNorm(double db, double floor_db) {
    double span;
    double norm;

    if (!isfinite(db) || floor_db >= 0.0) {
        return 0.0;
    }
    span = -floor_db;
    norm = (db - floor_db) / span;
    if (norm < 0.0) {
        return 0.0;
    }
    if (norm > 1.0) {
        return 1.0;
    }
    return norm;
}

static size_t TextLen(const char *text) {
    return text == NULL ? 0 : strlen(text);
}

static void PrintRight(int y, const char *text) {
    int x = FrameW() - 2 - (int) TextLen(text);

    FramePrint(x, y, text);
}

static int ScaleCells(double norm, int width) {
    int cells;

    if (norm <= 0.0 || width <= 0) {
        return 0;
    }
    cells = (int) ceil(norm * (double) width);
    if (cells < 1) {
        cells = 1;
    }
    if (cells > width) {
        cells = width;
    }
    return cells;
}

/*
 * Одна шкала: '#' — сглаженный текущий пик, '|' — удержанный пик, если он
 * выше текущего. Смысл маркера дублируется в нижней строке-легенде.
 */
static void DrawPeakHoldScale(int y, const Meter *meter, double floor_db,
                              int bar_width) {
    int i;
    int fill;
    int hold_cells;

    if (bar_width < 1) {
        bar_width = 1;
    }

    fill = ScaleCells(DbToNorm(meter->bar_db, floor_db), bar_width);
    hold_cells = ScaleCells(DbToNorm(meter->hold_db, floor_db), bar_width);

    FramePrint(2, y, "PEAK/HOLD [");
    for (i = 0; i < bar_width; i++) {
        FramePut(13 + i, y, i < fill ? '#' : '.');
    }
    if (hold_cells > fill) {
        FramePut(13 + hold_cells - 1, y, '|');
    }
    FramePut(13 + bar_width, y, ']');
}

static void DrawPeakHoldValues(int y, const Meter *meter) {
    char peak[32];
    char hold[32];
    char text[96];

    MeterFormatDbfs(peak, sizeof peak, meter->peak_db);
    MeterFormatDbfs(hold, sizeof hold, meter->hold_db);
    (void) snprintf(text, sizeof text, "PEAK %s   HOLD %s", peak, hold);
    FramePrint(2, y, text);
}

static void DrawHistory(const RenderView *view, int top, int bottom,
                        double floor_db) {
    const History *history = view->history;
    int plot_x = 10;
    int plot_w = FrameW() - 12;
    int rows = bottom - top + 1;
    int plotted;
    int start_x;
    int i;
    char caption[32];

    if (plot_w < 1) {
        plot_w = 1;
    }
    if (rows < 1) {
        return;
    }

    /* Заголовок и длительность видимого окна графика. */
    FramePrint(2, top - 1, "PEAK HISTORY");
    (void) snprintf(caption, sizeof caption, "window %.1f s",
                    (double) plot_w * history->interval);
    PrintRight(top - 1, caption);

    for (i = 0; i < rows; i++) {
        if (i == 0 || i == rows - 1 || (rows >= 5 && i == rows / 2)) {
            double db = floor_db * (double) i / (double) (rows - 1);
            char label[16];

            (void) snprintf(label, sizeof label, "%4d dB",
                            (int) lround(db));
            FramePrint(2, top + i, label);
        }
    }

    plotted = (int) HistoryCount(history);
    if (plotted > plot_w) {
        plotted = plot_w;
    }
    start_x = plot_x + plot_w - plotted;

    for (i = 0; i < plotted; i++) {
        double db = HistoryGet(history,
                               HistoryCount(history) - (size_t) plotted +
                                   (size_t) i);
        double norm = DbToNorm(db, floor_db);
        int cells;
        int r;

        if (norm <= 0.0) {
            continue;
        }
        cells = (int) ceil(norm * (double) rows);
        if (cells < 1) {
            cells = 1;
        }
        if (cells > rows) {
            cells = rows;
        }
        for (r = 0; r < cells; r++) {
            FramePut(start_x + i, bottom - r, '#');
        }
    }
}

void RenderScreen(const RenderView *view) {
    const Meter *meter;
    char stats[48];
    char footer[96];
    char max_field[32];
    int w;
    int h;
    int bar_width;
    int graph_top = 7;
    int graph_bottom;
    double floor_db;

    InitFrame();
    if (view == NULL || view->meter == NULL || view->history == NULL) {
        return;
    }
    w = FrameW();
    h = FrameH();
    if (w < FRAME_MIN_W || h < FRAME_MIN_H) {
        return;
    }

    meter = view->meter;

    floor_db = meter->config.floor_db;
    bar_width = w - 16;

    /* Заголовок и параметры источника. */
    FramePrint(2, 1, "PEAK DETECTOR");
    (void) snprintf(stats, sizeof stats, "%s  %.1f kHz  mono  S16LE",
                    view->source_label != NULL ? view->source_label : "SRC",
                    (double) view->sample_rate / 1000.0);
    PrintRight(1, stats);

    DrawPeakHoldScale(3, meter, floor_db, bar_width);
    DrawPeakHoldValues(4, meter);

    graph_bottom = h - 4;
    DrawHistory(view, graph_top, graph_bottom, floor_db);

    MeterFormatDbfs(max_field, sizeof max_field, meter->max_db);
    (void) snprintf(footer, sizeof footer, "MAX %s   CLIP: %s", max_field,
                    meter->clipping ? "YES" : "NO");
    FramePrint(2, h - 3, footer);

    (void) snprintf(footer, sizeof footer,
                    "Ctrl+C exit   | = HOLD (%.1f s)   floor %.0f dBFS   %u fps",
                    meter->config.hold_seconds, meter->config.floor_db,
                    view->fps);
    FramePrint(2, h - 2, footer);
}
