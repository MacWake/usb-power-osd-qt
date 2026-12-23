#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "CurrentGraph.h"
#include "DeviceManager.h"
#include "DeviceSelectionDialog.h"
#include "MeasurementHistory.h"
#include "MeasurementPipeline.h"
#include "OsdSettings.h"
#include "PowerMonitor.h"
#include "SettingsDialog.h"
#include "AudioGenerator.h"
#include <QMainWindow>
#include <QMenu>
#include <QSystemTrayIcon>
#include <QTimer>
#include <QAudioSink>

QT_BEGIN_NAMESPACE
class QLabel;
class QProgressBar;
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(OsdSettings *settings, QWidget *parent = nullptr);

    ~MainWindow() override;

    void startReconnectTimer() const;

    void showStatusMessage(const QString &message, int hideAfterMs);

    // Public getter for settings
    [[nodiscard]] OsdSettings *getSettings() const { return settings; }
    [[nodiscard]] DeviceManager *getDeviceManager() const { return m_deviceManager; }

    void onPrimaryFontChanged(const QFont &font);

    void onSecondaryFontChanged(const QFont &font);

    void onColorChanged();

private slots:
    PowerData normalize(const PowerData &data);

    void onPowerDataReceived(const PowerData &data);

    void onDeviceConnected(const QString &deviceName);

    void onDeviceDisconnected();

    void onBtDiscoveryStatusChanged(const QString &message);

    void showSettings();

    void updateLabels();

    void hideStatusBar();

    void connectLastDevice(bool reconnecting);

    void toggleEnergy() const;

    void showDeviceSelectionDialog();

    void resetMeasurementHistory();

    void setBaseCurrent();

    void resetBaseCurrent();

    void showAboutDialog();
    void showUserManual();

    void toggleAudio();
    void toggleGraphLogScale();
    void toggleGraphPeaks();

protected:
    void resizeEvent(QResizeEvent *event) override;

    void moveEvent(QMoveEvent *event) override;

    bool eventFilter(QObject *obj, QEvent *event) override;

    void keyPressEvent(QKeyEvent *event) override;

private:
    void setupUI();

    void updateUINoData();

    void setBackgroundColor(const QColor &color);

    void positionWidgets();

    PowerMonitor *m_powerMonitor;
    DeviceManager *m_deviceManager;
    SettingsDialog *m_settingsdialog;
    OsdSettings *settings = nullptr;
    MeasurementHistory *m_history = nullptr;
    MeasurementPipeline *m_pipeline = nullptr;
    DeviceSelectionDialog *m_deviceSelectionDialog;

    QTimer *m_updateTimer;
    QTimer *m_statusBarHideTimer;

    // UI members
    QLabel *lblVoltage;
    QLabel *lblCurrent;
    QLabel *lblPower;
    QLabel *lblEnergy;
    QLabel *lblMinMaxCurrent;
    QLabel *lblPause; // shown while history collection is paused
    QFont fntPrimary;
    QFont fntSecondary;

    CurrentGraph *m_currentGraph;
    QTimer *m_reconnect_timer;
    PowerData lastDataRaw;

    QAudioSink *m_audioSink = nullptr;
    AudioGenerator *m_audioGenerator = nullptr;
};

#endif // MAINWINDOW_H
