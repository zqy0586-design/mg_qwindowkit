// Copyright (C) 2023-2024 Stdware Collections (https://www.github.com/stdware)
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <QtCore/QObject>
#include <QtQuick/QQuickWindow>

class WindowHelper : public QObject {
    Q_OBJECT

public:
    using QObject::QObject;

    Q_INVOKABLE void applyFramelessChrome(QQuickWindow *window, int radius, bool rounded);
};
