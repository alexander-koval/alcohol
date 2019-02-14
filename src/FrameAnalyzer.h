#ifndef FRAMEANALYZER_H
#define FRAMEANALYZER_H

#include <QObject>
#include <QVideoProbe>
#include <QElapsedTimer>
#include <QAbstractVideoSurface>
#include <QRunnable>
#include <QZXing>

class FrameDecoder : public QZXing, public QRunnable {
Q_OBJECT
using Base = QZXing;
public:
    FrameDecoder(QVideoFrame&& frame);

    ~FrameDecoder() override;

    void run() override;

private:
    QVideoFrame m_frame;
};

class FrameAnalyzer : public QObject
{
Q_OBJECT
Q_PROPERTY(QObject* source READ source WRITE setSource)
using Base = QObject;
public:
    FrameAnalyzer();

    QObject *source() const;

    void setSource(QObject *source);

public slots:
    void processFrame(QVideoFrame frame);

private:
    QObject* m_source;
    QVideoProbe m_probe;
    QElapsedTimer m_timer;
};

#endif // FRAMEANALYZER_H
