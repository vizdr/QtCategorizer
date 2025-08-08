#pragma once

#include <QObject>
#include "stdafx.h"

class KeyEnterReceiver
    : public QObject
{
    Q_OBJECT

protected:
    bool eventFilter(QObject* obj, QEvent* event);

public:
signals:
    void notifyEnter();
    
    
};

