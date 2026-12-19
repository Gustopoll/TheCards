#ifndef SETTINGSSCREEN_H
#define SETTINGSSCREEN_H

#include "src/Screens/screenmanager.h"
#include "src/Settings/settingsmanager.h"

#include <QWidget>

#include <functional>
#include <vector>

namespace Ui {
class SettingsScreen;
}

class SettingsScreen : public ScreenWidget
{
    Q_OBJECT

public:
    SettingsScreen(
        ScreenManager& screenManager,
        Settings::SettingsManager& settings,
        QWidget* parent = nullptr);
    ~SettingsScreen() override;

    void OnScreenActive() override;
    void OnScreenInactive() override;

private slots:
    void on_pushButton_clicked();

private:
    void BuildUi();
    void AddGroupTab(const Settings::GroupInfo& group);
    QWidget* CreateControlForSetting(const Settings::Setting& setting, QWidget* parent);
    QWidget* CreateCheckBoxControl(const Settings::Setting& setting, QWidget* parent);
    QWidget* CreateLineEditControl(const Settings::Setting& setting, QWidget* parent, bool numericOnly);
    void RefreshValues();

    Ui::SettingsScreen* ui;

    ScreenManager& _screenManager;
    Settings::SettingsManager& _settings;

    QWidget* _parent = nullptr;
    bool _uiBuilt = false;
    std::vector<std::function<void()>> _refreshCallbacks;
};

#endif // SETTINGSSCREEN_H
