#include "settingsscreen.h"
#include "ui_settingsscreen.h"
#include "src/Screens/stylesheetcontroller.h"

#include <QCheckBox>
#include <QDebug>
#include <QFont>
#include <QGridLayout>
#include <QIntValidator>
#include <QLabel>
#include <QLineEdit>
#include <QSignalBlocker>
#include <QSpacerItem>

#include <algorithm>
#include <cctype>
#include <limits>
#include <string_view>

namespace
{

enum class SettingControlType
{
    Bool,
    Int,
    String
};

SettingControlType InferControlType(const std::string_view defaultValue)
{
    if (defaultValue == "true" || defaultValue == "false")
        return SettingControlType::Bool;

    const bool isAllDigits = !defaultValue.empty() && std::all_of(
        defaultValue.begin(),
        defaultValue.end(),
        [](const unsigned char ch) { return std::isdigit(ch) != 0; });

    return isAllDigits ? SettingControlType::Int : SettingControlType::String;
}

QString ToQString(const std::string_view text)
{
    return QString::fromUtf8(text.data(), static_cast<qsizetype>(text.size()));
}

} // namespace

SettingsScreen::SettingsScreen(
    ScreenManager& screenManager,
    Settings::SettingsManager& settings,
    QWidget* parent)
    : ScreenWidget(parent)
    , ui(new Ui::SettingsScreen)
    , _screenManager(screenManager)
    , _settings(settings)
    , _parent(parent)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    StyleSheetController styleSheetController;
    const auto style = styleSheetController.GetStyleSheet(kStyleSettingsScreenPath);
    if (!style.isEmpty())
    {
        setStyleSheet(style);
    }
}

SettingsScreen::~SettingsScreen()
{
    delete ui;
}

void SettingsScreen::OnScreenActive()
{
    if (!_uiBuilt)
    {
        BuildUi();
        _uiBuilt = true;
    }

    RefreshValues();
}

void SettingsScreen::OnScreenInactive()
{
    qDebug() << "settings are no longer active";
}

void SettingsScreen::on_pushButton_clicked()
{
    if (!_screenManager.GoBack())
    {
        _screenManager.ShowScreen(ScreenState::Game);
    }
}

void SettingsScreen::BuildUi()
{
    ui->tabWidget->clear();
    _refreshCallbacks.clear();

    for (const auto& group : _settings.GetGroups())
        AddGroupTab(group);
}

void SettingsScreen::AddGroupTab(const Settings::GroupInfo& group)
{
    auto* tab = new QWidget(ui->tabWidget);
    tab->setObjectName(QStringLiteral("settingsTab"));
    auto* grid = new QGridLayout(tab);
    grid->setContentsMargins(18, 18, 18, 18);
    grid->setSpacing(12);
    grid->setColumnStretch(1, 1);

    int row = 0;
    for (const auto& setting : group.settings)
    {
        auto* label = new QLabel(ToQString(setting.displayName), tab);
        label->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        label->setMinimumSize(0, 30);

        QFont labelFont;
        labelFont.setPointSize(10);
        labelFont.setBold(true);
        label->setFont(labelFont);

        QWidget* control = CreateControlForSetting(setting, tab);

        grid->addWidget(label, row, 0);
        grid->addWidget(control, row, 2);
        ++row;
    }

    grid->addItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding), row, 0);
    ui->tabWidget->addTab(tab, QString::fromStdString(group.name));
}

QWidget* SettingsScreen::CreateControlForSetting(const Settings::Setting& setting, QWidget* parent)
{
    switch (InferControlType(setting.defaultValue))
    {
        case SettingControlType::Bool:
            return CreateCheckBoxControl(setting, parent);
        case SettingControlType::Int:
            return CreateLineEditControl(setting, parent, true);
        case SettingControlType::String:
            return CreateLineEditControl(setting, parent, false);
    }

    return CreateLineEditControl(setting, parent, false);
}

QWidget* SettingsScreen::CreateCheckBoxControl(const Settings::Setting& setting, QWidget* parent)
{
    auto* checkBox = new QCheckBox(parent);
    QFont font;
    font.setPointSize(13);
    checkBox->setFont(font);

    connect(checkBox, &QCheckBox::toggled, this, [this, checkBox, setting](const bool checked)
    {
        checkBox->setText(checked ? "On" : "Off");
        _settings.SetValue(setting, checked ? "true" : "false");
    });

    _refreshCallbacks.emplace_back([this, checkBox, setting]()
    {
        const QSignalBlocker blocker(checkBox);
        const bool checked = (_settings.GetValue(setting) == "true");
        checkBox->setChecked(checked);
        checkBox->setText(checked ? "On" : "Off");
    });

    return checkBox;
}

QWidget* SettingsScreen::CreateLineEditControl(
    const Settings::Setting& setting,
    QWidget* parent,
    const bool numericOnly)
{
    auto* lineEdit = new QLineEdit(parent);
    lineEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);

    QFont font;
    font.setPointSize(10);
    lineEdit->setFont(font);

    if (numericOnly)
        lineEdit->setValidator(new QIntValidator(0, std::numeric_limits<int>::max(), lineEdit));

    connect(lineEdit, &QLineEdit::textChanged, this, [this, setting](const QString& text)
    {
        _settings.SetValue(setting, text.toStdString());
    });

    _refreshCallbacks.emplace_back([this, lineEdit, setting]()
    {
        const QSignalBlocker blocker(lineEdit);
        lineEdit->setText(QString::fromStdString(_settings.GetValue(setting)));
    });

    return lineEdit;
}

void SettingsScreen::RefreshValues()
{
    for (const auto& refresh : _refreshCallbacks)
        refresh();
}
