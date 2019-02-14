#include "FrameAnalyzer.h"
#include <QCamera>
#include <QVideoFrame>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

namespace {
    static const qint64 timeout = 1000;
}

FrameDecoder::FrameDecoder(QVideoFrame &&frame)
    : Base()
    , QRunnable()
    , m_frame(std::move(frame)) {

}

FrameDecoder::~FrameDecoder() {

}

void FrameDecoder::run() {
        qDebug() << "DECODE";
        if (m_frame.map(QAbstractVideoBuffer::ReadOnly)) {
            QVideoFrame::PixelFormat format = m_frame.pixelFormat();
            if (format == QVideoFrame::Format_YUV420P ||
                    format == QVideoFrame::Format_NV12 ||
                    format == QVideoFrame::Format_NV21) {
                QImage image(m_frame.bits(), m_frame.width(), m_frame.height(), m_frame.bytesPerLine(), QImage::Format_Grayscale8);
                this->decodeImage(image);
            } else if (format == QVideoFrame::Format_BGR32) {
                QImage tmp(m_frame.bits(), m_frame.width(), m_frame.height(), m_frame.bytesPerLine(), QImage::Format_ARGB32);
                QImage image(tmp.convertToFormat(QImage::Format_Grayscale8));
                this->decodeImage(image);
            }
            m_frame.unmap();
        }
}

FrameAnalyzer::FrameAnalyzer()
    : Base()
    , m_source()
    , m_probe()
    , m_timer() {

}

QObject *FrameAnalyzer::source() const {
    return m_source;
}

void FrameAnalyzer::setSource(QObject *source) {
    m_source = source;
    QCamera *camera = qvariant_cast<QCamera*>(source->property("mediaObject"));
    if (m_probe.setSource(camera)) {
        connect(&m_probe, &QVideoProbe::videoFrameProbed, this, &FrameAnalyzer::processFrame);
        m_timer.start();
    } else {
        qDebug() << "Couln't set camera to C++ backend";
    }
}

void FrameAnalyzer::processFrame(QVideoFrame frame) {
    if (!frame.isValid()) return;
    int maxThreads = QThreadPool::globalInstance()->maxThreadCount();
    int currTreads = QThreadPool::globalInstance()->activeThreadCount();
    qDebug() << currTreads << " " << maxThreads;
    if (m_timer.hasExpired(timeout) && currTreads < maxThreads) {
        qDebug() << "FRAME PROCESSING " << frame.isValid();
        FrameDecoder* decoder = new FrameDecoder(std::move(frame));
        QThreadPool::globalInstance()->start(decoder);
        m_timer.restart();
    }

}
