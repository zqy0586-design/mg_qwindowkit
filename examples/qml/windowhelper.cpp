// Copyright (C) 2023-2024 Stdware Collections (https://www.github.com/stdware)
// SPDX-License-Identifier: Apache-2.0

#include "windowhelper.h"

#include <QtCore/qmath.h>

#ifdef Q_OS_WIN
#  include <windows.h>
#  include <dwmapi.h>

namespace {

void clearDwmExtend(HWND hwnd) {
    MARGINS margins{0, 0, 0, 0};
    DwmExtendFrameIntoClientArea(hwnd, &margins);
}

void applyRoundedRegion(HWND hwnd, QQuickWindow *window, int radius) {
    const qreal dpr = window->effectiveDevicePixelRatio();
    const int w = qMax(1, qRound(window->width() * dpr));
    const int h = qMax(1, qRound(window->height() * dpr));
    const int r = qMax(1, qRound(radius * dpr));
    const int diameter = r * 2;

    HRGN rgn = CreateRoundRectRgn(0, 0, w + 1, h + 1, diameter, diameter);
    if (!rgn) {
        return;
    }
    SetWindowRgn(hwnd, rgn, TRUE);
}

void clearRoundedRegion(HWND hwnd) {
    SetWindowRgn(hwnd, nullptr, TRUE);
}

} // namespace
#endif

void WindowHelper::applyFramelessChrome(QQuickWindow *window, int radius, bool rounded) {
#ifdef Q_OS_WIN
    if (!window) {
        return;
    }

    const WId wid = window->winId();
    if (!wid) {
        return;
    }

    const auto hwnd = reinterpret_cast<HWND>(wid);
    clearDwmExtend(hwnd);
    if (rounded && radius > 0) {
        applyRoundedRegion(hwnd, window, radius);
    } else {
        clearRoundedRegion(hwnd);
    }
#else
    Q_UNUSED(window);
    Q_UNUSED(radius);
    Q_UNUSED(rounded);
#endif
}
