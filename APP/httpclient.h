#ifndef HTTPCLIENT_H
#define HTTPCLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QHttpMultiPart>
#include <QJsonDocument>
#include <QJsonObject>

#include <QNetworkRequest>
#include <QHttpPart>
#include <QFile>
#include <QFileInfo>
#include <QUrl>
#include <QTimer>
class HttpClient : public QObject
{
    Q_OBJECT
public:
    explicit HttpClient(QObject *parent = nullptr);

    // HTTP请求方法
    void get(const QString &url, const QMap<QString, QString> &headers = {});
    void post(const QString &url, const QByteArray &data, const QMap<QString, QString> &headers = {});
    void put(const QString &url, const QByteArray &data, const QMap<QString, QString> &headers = {});
    void deleteResource(const QString &url, const QMap<QString, QString> &headers = {});

    // 发送JSON数据
    void postJson(const QString &url, const QJsonObject &json, const QMap<QString, QString> &headers = {});
    void putJson(const QString &url, const QJsonObject &json, const QMap<QString, QString> &headers = {});

    // 上传文件方法
    void sendPostRequest(const QString &url, const QString &filePath, const QString &labelNumber);

signals:
    // 请求完成信号
    void jsonResponseReceived(const QJsonObject &json);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *manager;
    // 添加公共头部
    QNetworkRequest createRequest(const QString &url, const QMap<QString, QString> &headers);
};

#endif // HTTPCLIENT_H
