#ifndef FRAMEANALYZER_H
#define FRAMEANALYZER_H

#include <QObject>
#include <QVideoProbe>
#include <QElapsedTimer>
#include <QAbstractVideoSurface>
#include <QRunnable>

class QZXing;

class FrameDecoder : public QObject, public QRunnable {
Q_OBJECT
public:
    FrameDecoder(QVideoFrame&& frame);

    ~FrameDecoder() override;

    void run() override;

public slots:
    void onTagFound(QString tag);

    void onDecodingFinished(bool success);

signals:
    void decodingFinished();

private:
    QZXing* m_decoder;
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
