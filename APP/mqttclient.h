#ifndef MQTTCLIENT_H
#define MQTTCLIENT_H

#include <mosquitto.h>
#include <QObject>
#include <QString>
#include <QJsonDocument>
#include <QJsonObject>

class MqttClient : public QObject
{
    Q_OBJECT
public:
    explicit MqttClient(QObject *parent = nullptr);

    ~MqttClient();

    void connectToBroker(const QString &host, int port, const QString &username, const QString &password);
    void subscribeToTopic(const QString &topic);
    void publishToTopic(const QString &topic, const QJsonObject &jsonObj);
    void disconnectFromBroker();

signals:
    void disConnect_sig();
    void onConnect_sig();
    void messageReceived_sig(const QString &message);

private:
    static void disConnect(struct mosquitto *mosq, void *obj, int rc);
    static void onConnect(struct mosquitto *mosq, void *obj, int rc);
    static void onMessage(struct mosquitto *mosq, void *obj, const struct mosquitto_message *message);

    mosquitto *mosq;
};

#endif // MQTTCLIENT_H
