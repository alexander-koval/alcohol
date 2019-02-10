#include "FrameAnalyzer.h"
#include <QCamera>
#include <QVideoFrame>
#include <QZXing>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

namespace {
    static const qint64 timeout = 1000;
}

FrameDecoder::FrameDecoder(QVideoFrame &&frame)
    : QObject()
    , QRunnable()
    , m_decoder(new QZXing())
    , m_frame(std::move(frame)) {
    connect(m_decoder, &QZXing::tagFound, this, &FrameDecoder::onTagFound);
    connect(m_decoder, &QZXing::decodingFinished, this, &FrameDecoder::onDecodingFinished);
}

FrameDecoder::~FrameDecoder() {
    qWarning() << "DELETE";
    delete m_decoder;
}

void FrameDecoder::run() {
        qDebug() << "DECODE";
        if (m_frame.map(QAbstractVideoBuffer::ReadOnly)) {
            connect(m_decoder, &QZXing::tagFound, this, &FrameDecoder::onTagFound);
            QVideoFrame::PixelFormat format = m_frame.pixelFormat();
            if (format == QVideoFrame::Format_YUV420P ||
                    format == QVideoFrame::Format_NV12 ||
                    format == QVideoFrame::Format_NV21) {
                QImage image(m_frame.bits(), m_frame.width(), m_frame.height(), m_frame.bytesPerLine(), QImage::Format_Grayscale8);
                m_decoder->decodeImage(image);
            } else if (format == QVideoFrame::Format_BGR32) {
                QImage tmp(m_frame.bits(), m_frame.width(), m_frame.height(), m_frame.bytesPerLine(), QImage::Format_ARGB32);
                QImage image(tmp.convertToFormat(QImage::Format_Grayscale8));
                m_decoder->decodeImage(image);
            }
            m_frame.unmap();
        }
}

void FrameDecoder::onTagFound(QString tag)
{
    qWarning() << tag;
}

void FrameDecoder::onDecodingFinished(bool success) {
    emit decodingFinished();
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
//        connect(decoder, &FrameDecoder::decodingFinished, decoder, &QObject::deleteLater);
        QThreadPool::globalInstance()->start(decoder);
//        QFutureWatcher<void> watcher;
//        QFuture<void> future = QtConcurrent::run(this, &FrameAnalyzer::decode, frame);
        m_timer.restart();
    }

}
