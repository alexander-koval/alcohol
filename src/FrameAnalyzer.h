#ifndef FRAMEANALYZER_H
#define FRAMEANALYZER_H

#include <QObject>
#include <QVideoProbe>
#include <QAbstractVideoSurface>

class QZXing;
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
    void onTagFound(QString tag);

private:
    QObject* m_source;
    QVideoProbe m_probe;
    QZXing* m_decoder;
//    QElapsedTime
};

#endif // FRAMEANALYZER_H
