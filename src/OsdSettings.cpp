#include "OsdSettings.h"

#include <algorithm>

#include "MainWindow.h"
#include "SettingsDialog.h"

#include <QApplication>
#include <QDebug>
#include <QtGui/qscreen.h>
#include <iostream>

OsdSettings::OsdSettings( // NOLINT(*-pro-type-member-init)
    const QString &organization, // NOLINT(*-pro-type-member-init)
    const QString &application, QObject *parent)
    : QSettings(organization, application, parent) {
    init();
}

void OsdSettings::init() {
    qreal scale = QApplication::primaryScreen()->devicePixelRatio();

    // Default settings
    always_on_top = false;
    is_energy_displayed = false;
    is_audio_enabled = false;
    graph_log_scale = false;
    show_graph_peaks = false;
    window_height = 300;
    window_width = 400;
    window_top = 0;
    window_left = 0;
    min_current = 0;
    current_diff_ma = 0;
    graph_pixels_per_second = 30.0;
    label_sample_window = 3;
    primary_font_size = static_cast<int>(static_cast<double>(24) * scale);
    secondary_font_size = static_cast<int>(static_cast<double>(18) * scale);
#if TARGET_OS_OSX
    primary_font_name = "Monaco";
    secondary_font_name = "Monaco";
#elif TARGET_OS_WINDOWS
    primary_font_name = "Arial";
    secondary_font_name = "Arial";
#else
    primary_font_name = "Roboto Mono";
    secondary_font_name = "Roboto Mono";
#endif
    color_bg = QColor(0, 0, 0);
    color_text = QColor(0xff, 0xff, 0xff);
    color_none = QColor(0xee, 0xee, 0xee);
    color_5v = QColor(0x00, 0xff, 0x00);
    color_9v = QColor(0x7f, 0xff, 0x00);
    color_15v = QColor(0x7f, 0x00, 0x7f);
    color_20v = QColor(0xff, 0xff, 0x00);
    color_28v = QColor(0xff, 0x00, 0x00);
    color_36v = QColor(0x00, 0xff, 0xff);
    color_48v = QColor(0x00, 0x00, 0xff);
    last_device = QString();
    loadSettings();
}

QColor OsdSettings::voltsRgb(PowerDelivery::PD_VOLTS volts) const {
    auto color = QColor(0xff, 0x33, 0x99);
    switch (volts) {
        case PowerDelivery::PD_NONE:
            color = color_none;
            break;
        case PowerDelivery::PD_5V:
            color = color_5v;
            break;
        case PowerDelivery::PD_9V:
            color = color_9v;
            break;
        case PowerDelivery::PD_15V:
            color = color_15v;
            break;
        case PowerDelivery::PD_20V:
            color = color_20v;
            break;
        case PowerDelivery::PD_28V:
            color = color_28v;
            break;
        case PowerDelivery::PD_36V:
            color = color_36v;
            break;
        case PowerDelivery::PD_48V:
            color = color_48v;
            break;
        default:
            // qWarning() << "Unknown voltage enum "<<volts;
            break;
    }
    return color;
}

void OsdSettings::saveSettings() {
    setValue("view/always_on_top", this->always_on_top);
    setValue("view/is_energy_displayed", this->is_energy_displayed);
    setValue("view/is_audio_enabled", this->is_audio_enabled);
    setValue("graph/log_scale", this->graph_log_scale);
    setValue("graph/show_peaks", this->show_graph_peaks);
    setValue("graph/source", static_cast<int>(this->graph_source));
    setValue("window/height", this->window_height);
    setValue("window/width", this->window_width);
    setValue("window/top", this->window_top);
    setValue("window/left", this->window_left);
    setValue("measurement/primary_font_name", this->primary_font_name);
    setValue("measurement/primary_font_size", this->primary_font_size);
    setValue("measurement/secondary_font_name", this->secondary_font_name);
    setValue("measurement/secondary_font_size", this->secondary_font_size);
    setValue("measurement/min_current", this->min_current);
    setValue("measurement/current_diff", this->current_diff_ma);
    setValue("graph/pixels_per_second", this->graph_pixels_per_second);
    setValue("label/sample_window", this->label_sample_window);
    setValue("colors/background", this->color_bg);
    setValue("colors/amps", this->color_text);
    setValue("colors/5v", this->color_5v);
    setValue("colors/9v", this->color_9v);
    setValue("colors/15v", this->color_15v);
    setValue("colors/20v", this->color_20v);
    setValue("colors/28v", this->color_28v);
    setValue("colors/36v", this->color_36v);
    setValue("colors/48v", this->color_48v);
    setValue("device/last", this->last_device);

    // Ensure settings are written to disk
    sync();
}

QColor OsdSettings::colorValue(const QString &key,
                               const QColor default_color) const {
    if (this->contains(key)) {
        return {value(key).toString()};
    }
    return default_color;
}

void OsdSettings::loadSettings() {
    this->always_on_top =
            value("view/always_on_top", this->always_on_top).toBool();
    this->is_energy_displayed =
            value("view/is_energy_displayed", this->is_energy_displayed).toBool();
    this->is_audio_enabled =
            value("view/is_audio_enabled", this->is_audio_enabled).toBool();
    this->graph_log_scale =
            value("graph/log_scale", this->graph_log_scale).toBool();
    this->show_graph_peaks =
            value("graph/show_peaks", this->show_graph_peaks).toBool();
    this->graph_source = static_cast<GraphSource>(std::clamp(
            value("graph/source", static_cast<int>(this->graph_source)).toInt(),
            0, 2));
    this->window_height = value("window/height", this->window_height).toInt();
    this->window_width = value("window/width", this->window_width).toInt();
    this->window_top = value("window/top", this->window_top).toInt();
    this->window_left = value("window/left", this->window_left).toInt();
    this->primary_font_name =
            value("measurement/primary_font_name", this->primary_font_name)
            .toString();
    this->primary_font_size =
            value("measurement/primary_font_size", this->primary_font_size).toInt();
    this->secondary_font_name =
            value("measurement/secondary_font_name", this->secondary_font_name)
            .toString();
    this->secondary_font_size =
            value("measurement/secondary_font_size", this->secondary_font_size)
            .toInt();
    this->min_current =
            value("measurement/min_current", this->min_current).toFloat();
    this->current_diff_ma =
            value("measurement/current_diff", this->current_diff_ma).toInt();
    this->graph_pixels_per_second =
            value("graph/pixels_per_second", this->graph_pixels_per_second).toDouble();
    this->label_sample_window =
            value("label/sample_window", this->label_sample_window).toInt();

    this->color_text = colorValue("colors/amps", this->color_text);
    this->color_5v = colorValue("colors/5v", this->color_5v);
    this->color_9v = colorValue("colors/9v", this->color_9v);
    this->color_15v = colorValue("colors/15v", this->color_15v);
    this->color_20v = colorValue("colors/20v", this->color_20v);
    this->color_28v = colorValue("colors/28v", this->color_28v);
    this->color_36v = colorValue("colors/36v", this->color_36v);
    this->color_48v = colorValue("colors/48v", this->color_48v);
    this->last_device = value("device/last", this->last_device).toString();
}
