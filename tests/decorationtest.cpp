#include "breezegeometry.h"
#include "breezeexceptionlist.h"
#include "config-breeze.h"

#include <KCModule>
#include <KFontRequester>
#include <KPluginFactory>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFileInfo>
#include <QSpinBox>
#include <QTemporaryDir>
#include <QTest>
#include <memory>

#ifdef DECORATION_PATH
#include <KDecoration3/Decoration>
#include <KDecoration3/DecorationButtonGroup>
#include <KDecoration3/DecorationSettings>
#include <QHoverEvent>
#include <QPainter>
#include <QPluginLoader>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QVariantAnimation>
#endif

class DecorationTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void projectIdentity()
    {
        const KPluginMetaData panel(QStringLiteral(KCM_PATH));
        QCOMPARE(panel.name(), QStringLiteral("Sierra Breeze Enhanced"));
        QCOMPARE(panel.pluginId(), QStringLiteral("kcm_sierrabreezeenhanceddecoration"));
        Breeze::InternalSettings defaults;
        QCOMPARE(QFileInfo(defaults.config()->name()).fileName(), QStringLiteral("sierrabreezeenhancedrc"));
#ifdef DECORATION_PATH
        const KPluginMetaData decoration(QStringLiteral(DECORATION_PATH));
        QCOMPARE(decoration.name(), panel.name());
        QCOMPARE(decoration.pluginId(), QStringLiteral("sierrabreezeenhanced"));
        QCOMPARE(decoration.value(QStringLiteral("X-KDE-ConfigModule")), panel.pluginId());
        QCOMPARE(decoration.rawData().value("org.kde.kdecoration3").toObject().value("defaultTheme").toString(), panel.name());
#endif
    }

    void cornerSettings()
    {
        auto result = KPluginFactory::instantiatePlugin<KCModule>(KPluginMetaData(QStringLiteral(KCM_PATH)));
        QVERIFY2(result, qPrintable(result.errorString));
        std::unique_ptr<KCModule> module(result.plugin);
        module->load();
        auto top = module->widget()->findChild<QCheckBox *>("roundedTopCornersWhenMaximized");
        auto bottom = module->widget()->findChild<QCheckBox *>("roundedBottomCorners");
        auto radius = module->widget()->findChild<QSpinBox *>("cornerRadiusSpinBox");
        auto spacing = module->widget()->findChild<QCheckBox *>("fractionalTitleSpacing");
        auto mac = module->widget()->findChild<QCheckBox *>("macOsButtonLayout");
        QVERIFY(top && bottom && radius && spacing && mac);
        for (auto option : {spacing, mac}) {
            QVERIFY(!option->isChecked());
            option->click();
            QVERIFY(module->needsSave());
            module->save();
            module->load();
            QVERIFY(option->isChecked() && !module->needsSave());
            module->defaults();
            QVERIFY(!option->isChecked() && module->needsSave());
            module->save();
            module->load();
            QVERIFY(!option->isChecked() && !module->needsSave());
        }
        QVERIFY(!top->isChecked() && !bottom->isChecked());
        QCOMPARE(radius->value(), 10);
        QCOMPARE(module->widget()->findChild<QSpinBox *>("hOffset")->value(), 2);
        QCOMPARE(module->widget()->findChild<QComboBox *>("titleAlignment")->currentIndex(),
                 int(Breeze::InternalSettings::AlignCenterFullWidth));
        top->click();
        QVERIFY(module->needsSave());
        module->save();
        module->load();
        QVERIFY(top->isChecked() && !bottom->isChecked());
        QVERIFY(!module->needsSave());
        module->defaults();
        QVERIFY(!top->isChecked() && module->needsSave());
        module->load();
        QVERIFY(top->isChecked() && !module->needsSave());

        QCOMPARE(bottom->isHidden(), !BREEZE_HAVE_BORDER_RADIUS);
        bottom->click();
        radius->setValue(8);
        module->save();
        module->load();
        QVERIFY(top->isChecked() && bottom->isChecked());
        QCOMPARE(radius->value(), 8);
        module->defaults();
        QVERIFY(module->needsSave());
        QVERIFY(!top->isChecked() && !bottom->isChecked());
        module->save();
        module->load();
        QVERIFY(!top->isChecked() && !bottom->isChecked());
    }

    void titleFontSetting()
    {
        auto result = KPluginFactory::instantiatePlugin<KCModule>(KPluginMetaData(QStringLiteral(KCM_PATH)));
        QVERIFY2(result, qPrintable(result.errorString));
        std::unique_ptr<KCModule> module(result.plugin);
        module->load();
        auto picker = module->widget()->findChild<KFontRequester *>("titleBarFont");
        auto system = module->widget()->findChild<QCheckBox *>("systemTitleBarFont");
        QVERIFY(picker && system);
        const auto saved = []() {
            Breeze::InternalSettings settings;
            settings.load();
            return settings.titleBarFont();
        };
        QVERIFY(system->isChecked() && !module->needsSave());
        const QFont plasma = picker->font();
        QFont custom = plasma;
        custom.setPointSize(plasma.pointSize() + 7);

        // Choosing a font stops following Plasma. The checkbox and Defaults both go back to it.
        for (bool defaults : {false, true}) {
            picker->setFont(custom);
            Q_EMIT picker->fontSelected(custom);
            QVERIFY(!system->isChecked() && module->needsSave());
            module->save();
            module->load();
            QCOMPARE(saved(), custom.toString());
            QCOMPARE(picker->font().toString(), custom.toString());
            QVERIFY(!system->isChecked() && !module->needsSave());
            if (defaults)
                module->defaults();
            else
                system->click();
            QVERIFY(system->isChecked() && module->needsSave());
            QCOMPARE(picker->font(), plasma);
            module->save();
            module->load();
            QVERIFY(saved().isEmpty());
            QVERIFY(system->isChecked() && !module->needsSave());
        }
    }

    void buttonStyles()
    {
        auto result = KPluginFactory::instantiatePlugin<KCModule>(KPluginMetaData(QStringLiteral(KCM_PATH)));
        QVERIFY2(result, qPrintable(result.errorString));
        std::unique_ptr<KCModule> module(result.plugin);
        module->load();
        auto list = module->widget()->findChild<QComboBox *>("buttonStyle");
        Breeze::InternalSettings settings;
        const auto item = dynamic_cast<KCoreConfigSkeleton::ItemEnum *>(settings.findItem("ButtonStyle"));
        QVERIFY(list && item);
        // Every style in the schema must be listed in the panel and survive a save.
        for (int style = 0; style < item->choices().size(); ++style) {
            const int index = list->findData(style);
            QVERIFY2(index >= 0, qPrintable(item->choices().at(style).name));
            list->setCurrentIndex(index);
            module->save();
            module->load();
            QCOMPARE(list->currentIndex(), index);
            QVERIFY(!module->needsSave());
            settings.load();
            QCOMPARE(settings.buttonStyle(), style);
        }
        // The arrow keys skip category headers.
        list->setCurrentIndex(list->findData(Breeze::InternalSettings::gnome));
        QTest::keyClick(list, Qt::Key_Down);
        QCOMPARE(list->currentData(), QVariant(int(Breeze::InternalSettings::macGoldenGate)));
        module->defaults();
        QCOMPARE(list->currentData(), QVariant(int(Breeze::InternalSettings::macGoldenGateActive)));
        module->save();
    }

#ifdef DECORATION_PATH
    void decorationPreview()
    {
        Breeze::InternalSettings settings;
        settings.setTitleAlignment(Breeze::InternalSettings::AlignLeft);
        settings.setCornerRadius(8);
        settings.setRoundedBottomCorners(true);
        QVERIFY(settings.save());

        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData(R"(
            import QtQuick
            import org.kde.kwin.private.kdecoration as K
            K.Decoration {
                width: 600
                height: 300
                property K.Bridge factory: K.Bridge { plugin: "sierrabreezeenhanced" }
                bridge: factory.bridge
                settings: K.Settings { bridge: factory.bridge; borderSizesIndex: 0 }
            }
        )", QUrl());
        if (component.errorString().contains(QStringLiteral("is not installed")))
            QSKIP("KWin's decoration preview module is unavailable");
        QScopedPointer<QObject> preview(component.create());
        QVERIFY2(preview, qPrintable(component.errorString()));
        QVERIFY(QPluginLoader(QStringLiteral(DECORATION_PATH)).isLoaded());
        auto decoration = preview->property("decoration").value<KDecoration3::Decoration *>();
        auto client = preview->property("client").value<QObject *>();
        QVERIFY(decoration && client);
        QVERIFY(client->setProperty("caption", QStringLiteral("Left aligned window")));
        QVERIFY(client->setProperty("width", 480.8));
        QCoreApplication::processEvents();
        QCOMPARE(decoration->size().width(), 480.8);
        QVERIFY(decoration->borderTop() > 0);
        const auto render = [decoration]() {
            QImage image(decoration->size().toSize(), QImage::Format_ARGB32_Premultiplied);
            image.fill(Qt::transparent);
            QPainter painter(&image);
            decoration->paint(&painter, decoration->rect());
            return image;
        };
        const auto image = render();
        const int y = int(decoration->borderTop()) / 2;
        QVERIFY(image.pixelColor(image.width() - 1, y).alpha() > 0);
        QVERIFY(client->setProperty("caption", QString()));
        const auto blank = render();
        const QRect leftHalf(0, 0, image.width() / 2, int(decoration->borderTop()));
        QVERIFY(image.copy(leftHalf) != blank.copy(leftHalf));
        QCOMPARE(image.copy(leftHalf.translated(leftHalf.width(), 0)),
                 blank.copy(leftHalf.translated(leftHalf.width(), 0)));
        QVERIFY(client->setProperty("caption", QString(300, QChar('W'))));
        QVERIFY(client->setProperty("width", 90.5));
        QVERIFY(!render().isNull());
        QVERIFY(client->setProperty("width", 480.8));
#if BREEZE_HAVE_BORDER_RADIUS
        QVERIFY(decoration->borderRadius().bottomLeft() > 0);
        QVERIFY(client->setProperty("bordersLeftEdge", true));
        QCOMPARE(decoration->borderRadius().bottomLeft(), 0.);
        QVERIFY(decoration->borderRadius().bottomRight() > 0);
#endif
        QVERIFY(client->setProperty("maximizedHorizontally", true));
        QVERIFY(client->setProperty("maximizedVertically", true));
        QCOMPARE(decoration->titleBar().width(), decoration->size().width());
        QVERIFY(render().pixelColor(0, 0).alpha() > 0);
        settings.setRoundedTopCornersWhenMaximized(true);
        settings.setAnimationsDuration(400);
        QVERIFY(settings.save());
        auto previewSettings = preview->property("settings").value<QObject *>();
        QVERIFY(previewSettings);
        auto decorationSettings = previewSettings->property("settings").value<QObject *>();
        QVERIFY(decorationSettings);
        QVERIFY(QMetaObject::invokeMethod(decorationSettings, "reconfigured"));
        QCOMPARE(render().pixelColor(0, 0).alpha(), 0);
        // The buttons must pick up new settings on the same reload as the decoration.
        const auto animations = decoration->findChildren<QVariantAnimation *>();
        QVERIFY(animations.size() > 1);
        for (auto animation : animations)
            QCOMPARE(animation->duration(), 400);

        using Group = KDecoration3::DecorationButtonGroup;
        using Type = KDecoration3::DecorationButtonType;
        const auto layout = [decoration]() {
            QList<QList<Type>> groups;
            for (auto group : decoration->findChildren<Group *>()) {
                QList<Type> buttons;
                for (auto button : group->buttons())
                    buttons.append(button->type());
                groups.append(buttons);
            }
            return groups;
        };
        const auto original = layout();
        QCOMPARE(original.size(), 2);
        settings.setMacOsButtonLayout(true);
        QVERIFY(settings.save());
        QVERIFY(QMetaObject::invokeMethod(decorationSettings, "reconfigured"));
        QCoreApplication::processEvents();
        const QList<QList<Type>> expected{{Type::Close, Type::Minimize, Type::Maximize}, {}};
        QCOMPARE(layout(), expected);
        const auto left = decoration->findChildren<Group *>().first();
        QVERIFY(left->geometry().left() < decoration->size().width() / 2);
        const auto x = [left](int index) { return left->buttons().at(index)->geometry().left(); };
        QVERIFY(x(0) < x(1));
        // The window is still maximized here. Spacing must stay even at the screen edge.
        QCOMPARE(x(1) - x(0), x(2) - x(1));
        auto plasma = qobject_cast<KDecoration3::DecorationSettings *>(decorationSettings);
        QVERIFY(plasma);
        Q_EMIT plasma->decorationButtonsLeftChanged({Type::Menu});
        Q_EMIT plasma->decorationButtonsRightChanged({Type::Close});
        QCOMPARE(layout(), expected);
        settings.setMacOsButtonLayout(false);
        QVERIFY(settings.save());
        QVERIFY(QMetaObject::invokeMethod(decorationSettings, "reconfigured"));
        QCoreApplication::processEvents();
        QCOMPARE(layout(), original);
#if BREEZE_HAVE_BORDER_RADIUS
        QCOMPARE(decoration->borderRadius().bottomRight(), 0.);
#endif

        // Focus changes and unrelated reloads must reuse the rendered shadows.
        const auto reload = [&]() {
            return settings.save() && QMetaObject::invokeMethod(decorationSettings, "reconfigured");
        };
        const auto setActive = [client](bool active) {
            return client->setProperty("active", active) && client->property("active").toBool() == active;
        };
        QVERIFY(setActive(true));
        const auto shared = decoration->shadow();
        QVERIFY(shared);
        QVERIFY(setActive(false));
        QCOMPARE(decoration->shadow(), shared);
        QVERIFY(reload());
        QCOMPARE(decoration->shadow(), shared);

        settings.setSpecificShadowsInactiveWindows(true);
        settings.setShadowSizeInactiveWindows(Breeze::InternalSettings::ShadowSmallInactiveWindows);
        QVERIFY(reload());
        const auto inactive = decoration->shadow();
        QVERIFY(inactive && inactive != shared);
        QVERIFY(setActive(true));
        QCOMPARE(decoration->shadow(), shared);
        QVERIFY(setActive(false));
        QCOMPARE(decoration->shadow(), inactive);

        // An inactive window keeps its own shadow when the active one changes.
        settings.setShadowStrength(100);
        QVERIFY(reload());
        QCOMPARE(decoration->shadow(), inactive);
        QVERIFY(setActive(true));
        QVERIFY(decoration->shadow() && decoration->shadow() != shared);
        const auto weaker = decoration->shadow();
        settings.setCornerRadius(12);
        QVERIFY(reload());
        QVERIFY(decoration->shadow() != weaker);
        settings.setShadowSize(Breeze::InternalSettings::ShadowNone);
        QVERIFY(reload());
        QVERIFY(!decoration->shadow());

        // macOS Tahoe Active looks the same as SBE Sierra Active, with or without focus.
        for (bool active : {true, false}) {
            QVERIFY(setActive(active));
            QCoreApplication::processEvents();
            settings.setButtonStyle(Breeze::InternalSettings::sbeSierraActive);
            QVERIFY(reload());
            const auto sierra = render();
            settings.setButtonStyle(Breeze::InternalSettings::plasma);
            QVERIFY(reload());
            QVERIFY(render() != sierra);
            settings.setButtonStyle(Breeze::InternalSettings::macTahoeActive);
            QVERIFY(reload());
            QCOMPARE(render(), sierra);

            // macOS Golden Gate only loses its colors without focus. The Active variant keeps them.
            settings.setButtonStyle(Breeze::InternalSettings::macGoldenGateActive);
            QVERIFY(reload());
            const auto goldenGate = render();
            QVERIFY(goldenGate != sierra);
            settings.setButtonStyle(Breeze::InternalSettings::macGoldenGate);
            QVERIFY(reload());
            QCOMPARE(render() == goldenGate, active);
        }

        // Unison hovering lights every button as soon as the pointer lands on one, and none once it leaves.
        settings.setAnimationsEnabled(false);
        settings.setUnisonHovering(true);
        QVERIFY(reload());
        const auto hover = [decoration](QEvent::Type type, const QPointF &position) {
            QHoverEvent event(type, position, position, QPointF(-1, -1));
            QCoreApplication::sendEvent(decoration, &event);
        };
        const QPointF close = decoration->findChildren<Group *>().last()->buttons().last()->geometry().center();
        for (bool active : {true, false}) {
            QVERIFY(setActive(active));
            const auto idle = render();
            hover(QEvent::HoverEnter, close);
            const auto entered = render();
            QVERIFY(entered != idle);
            hover(QEvent::HoverMove, close);
            QCOMPARE(entered, render());
            hover(QEvent::HoverLeave, QPointF(-1, -1));
            QCOMPARE(render(), idle);
        }

        // The buttons and their padding set the title bar height. A title font only grows it when its text does not fit.
        const auto plasmaTitle = render();
        const auto plasmaTop = decoration->borderTop();
        const qreal buttonSize = decoration->findChildren<Group *>().last()->buttons().first()->geometry().width();
        const qreal room = buttonSize + plasma->smallSpacing() * settings.buttonPadding();
        const qreal margins = 2 * plasma->smallSpacing();
        QFont title = plasma->font();
        QSet<bool> covered;
        for (int size = 8; size <= 40; ++size) {
            title.setPixelSize(size);
            settings.setTitleBarFont(title.toString());
            QVERIFY(reload());
            QCoreApplication::processEvents();
            const qreal line = QFontMetrics(title).height();
            QCOMPARE(decoration->borderTop(), qMax(room, line) + margins);
            covered.insert(line > room);
        }
        QCOMPARE(covered.size(), 2);
        settings.setTitleBarFont(QString());
        QVERIFY(reload());
        QCoreApplication::processEvents();
        QCOMPARE(decoration->borderTop(), plasmaTop);
        QCOMPARE(render(), plasmaTitle);

        // Capitals line up with the buttons, whatever space the font reserves around its letters.
        QVERIFY(setActive(true));
        for (const auto &family : {plasma->font().family(), QStringLiteral("Noto Sans"), QStringLiteral("Open Sans")}) {
            title.setFamily(family);
            for (int size = 10; size <= 16; ++size) {
                title.setPixelSize(size);
                if (QFontMetrics(title).height() > room)
                    continue;
                settings.setTitleBarFont(title.toString());
                QVERIFY(reload());
                QCoreApplication::processEvents();
                QVERIFY(client->setProperty("caption", QString()));
                const auto untitled = render();
                QVERIFY(client->setProperty("caption", QStringLiteral("H")));
                const auto titled = render();
                int top = -1;
                int bottom = -1;
                for (int y = 0; y < decoration->borderTop(); ++y) {
                    for (int x = 0; x < titled.width(); ++x) {
                        if (qAbs(qGray(titled.pixel(x, y)) - qGray(untitled.pixel(x, y))) > 64) {
                            top = top < 0 ? y : top;
                            bottom = y + 1;
                            break;
                        }
                    }
                }
                QVERIFY(top >= 0);
                const auto closeButton = decoration->findChildren<Group *>().last()->buttons().last()->geometry();
                const qreal offset = (top + bottom) / 2. - (closeButton.top() + buttonSize / 2);
                QVERIFY2(qAbs(offset) <= 0.5, qPrintable(QStringLiteral("%1 %2px is off by %3").arg(family).arg(size).arg(offset)));
            }
        }
        settings.setTitleBarFont(QString());
        QVERIFY(reload());

        // KWin applies new borders some time after a reload. The layout must match once it does.
        QVERIFY(client->setProperty("maximizedHorizontally", false));
        QVERIFY(client->setProperty("maximizedVertically", false));
        QVERIFY(disconnect(decoration, &KDecoration3::Decoration::nextStateChanged, nullptr, nullptr));
        const auto oldTop = decoration->borderTop();
        settings.setButtonSize(Breeze::InternalSettings::ButtonVeryLarge);
        QVERIFY(reload());
        QCoreApplication::processEvents();
        QCOMPARE(decoration->borderTop(), oldTop);
        decoration->apply(decoration->nextState());
        QVERIFY(decoration->borderTop() > oldTop);
        // With the default offset, the corner button is as far from the top as from the side.
        const auto corner = decoration->findChildren<Group *>().last()->buttons().last()->geometry();
        QCOMPARE(corner.top(), decoration->size().width() - corner.right());
        const auto applied = render();
        const auto appliedTitleBar = decoration->titleBar();
        QVERIFY(reload());
        QCoreApplication::processEvents();
        QCOMPARE(appliedTitleBar, decoration->titleBar());
        QCOMPARE(applied, render());
    }
#endif

    void topCornerGeometry()
    {
        const QRectF rect(2.5, 1, 100.5, 32);
        QVERIFY(Breeze::CornerRadii().path({}).isEmpty());
        for (qreal radius : {0., 8., 100.}) {
            const auto path = Breeze::CornerRadii{radius, radius, 0, 0}.path(rect);
            QCOMPARE(path.boundingRect(), rect);
            for (qreal x : {rect.left() + 0.5, rect.right() - 0.5}) {
                QCOMPARE(path.contains(QPointF(x, rect.top() + 0.5)), radius == 0);
                QVERIFY(path.contains(QPointF(x, rect.bottom() - 0.5)));
            }
        }
    }

    void frameGeometry()
    {
        const QRectF frame(0, 0, 800.8, 400);
        QCOMPARE(Breeze::titleBarRect(frame, 32).right(), frame.right());
        const auto square = Breeze::windowCorners(10, {}, false, false, false);
        QVERIFY(square.path(frame).contains(QPointF(0.5, 399.5)));
        QVERIFY(square.path(frame).contains(QPointF(800.3, 399.5)));

        const auto tiled = Breeze::windowCorners(10, Qt::LeftEdge, false, false, true);
        const auto path = tiled.path(frame);
        QVERIFY(path.contains(QPointF(0.5, 0.5)));
        QVERIFY(path.contains(QPointF(0.5, 399.5)));
        QVERIFY(!path.contains(QPointF(800.3, 399.5)));
        QCOMPARE(tiled.bottomLeft, 0.);
        QCOMPARE(tiled.bottomRight, 10.);
        QCOMPARE(Breeze::windowCorners(10, Qt::BottomEdge, false, false, true).bottomRight, 0.);
        QCOMPARE(Breeze::windowCorners(10, Qt::RightEdge, false, false, true).bottomRight, 0.);

        const Qt::Edges all = Qt::LeftEdge | Qt::RightEdge | Qt::TopEdge | Qt::BottomEdge;
        QCOMPARE(Breeze::windowCorners(10, all, true, false, true).topLeft, 0.);
        const auto maximized = Breeze::windowCorners(10, all, true, true, true);
        QCOMPARE(maximized.topLeft, 10.);
        QCOMPARE(maximized.topRight, 10.);
        QCOMPARE(maximized.bottomLeft, 0.);
        QCOMPARE(maximized.bottomRight, 0.);
    }

    void titleFontSpacing()
    {
        QFont font(QStringLiteral("SF Pro Text"), 10);
        font.setHintingPreference(QFont::PreferFullHinting);
        QCOMPARE(Breeze::titleFont(font, {}, false), font);
        const QFont custom(QStringLiteral("Noto Sans"), 14);
        QCOMPARE(Breeze::titleFont(font, custom.toString(), false).toString(), custom.toString());
        QCOMPARE(Breeze::titleFont(font, QStringLiteral(",broken"), false), font);
        const auto adjusted = Breeze::titleFont(font, {}, true);
        QCOMPARE(adjusted.hintingPreference(), QFont::PreferVerticalHinting);
        QCOMPARE(adjusted.kerning(), font.kerning());
        QCOMPARE(adjusted.letterSpacing(), font.letterSpacing());
        QCOMPARE(font.hintingPreference(), QFont::PreferFullHinting);

        const auto fractionalWidths = [](const QFont &font) {
            const QFontMetricsF metrics(font);
            int count = 0;
            for (char letter = 'a'; letter <= 'z'; ++letter) {
                const qreal width = metrics.horizontalAdvance(QLatin1Char(letter));
                count += qAbs(width - qRound(width)) > 0.01;
            }
            return count;
        };
        QCOMPARE(fractionalWidths(font), 0);
        QVERIFY(fractionalWidths(adjusted) > 0);
    }

    void captionGeometry()
    {
        const QRectF area(20, 4, 760.8, 32);
        const QRectF right(700.5, 4, 60, 32);
        const auto leftAligned = Breeze::captionBounds(area, {}, right, 6, 2);
        QCOMPARE(leftAligned.left(), 28.);
        QCOMPARE(leftAligned.right(), 694.5);
        const QRectF left(24.5, 4, 33, 32);
        QCOMPARE(Breeze::captionBounds(area, left, {}, 6, 2).left(), 63.5);
        QVERIFY(Breeze::captionBounds(QRectF(0, 0, 55, 30), left, {}, 6, 2).isEmpty());
    }

    void topCornerCost()
    {
        QPainterPath path;
        QBENCHMARK {
            path = Breeze::CornerRadii{8, 8, 0, 0}.path(QRectF(0, 0, 1920, 36));
        }
        QVERIFY(!path.isEmpty());
    }

    void dialogOnlyRule()
    {
        Breeze::InternalSettings rule;
        rule.setEnabled(true);
        rule.setExceptionPattern(QStringLiteral("^Example$"));
        rule.setIsDialog(true);
        const QString name = QStringLiteral("Example");
        QVERIFY(!Breeze::ExceptionList::matches(rule, name, false));
        QVERIFY(Breeze::ExceptionList::matches(rule, name, true));
        QVERIFY(!Breeze::ExceptionList::matches(rule, QStringLiteral("Other"), true));
        rule.setIsDialog(false);
        QVERIFY(Breeze::ExceptionList::matches(rule, name, false));
        rule.setExceptionPattern(QStringLiteral("["));
        QVERIFY(!Breeze::ExceptionList::matches(rule, name, true));
        rule.setExceptionPattern(QString());
        QVERIFY(!Breeze::ExceptionList::matches(rule, name, true));
        rule.setExceptionPattern(name);
        rule.setEnabled(false);
        QVERIFY(!Breeze::ExceptionList::matches(rule, name, true));
    }

    void exceptionRoundTrip()
    {
        auto config = KSharedConfig::openConfig(QStringLiteral("exceptiontestrc"));
        auto rule = Breeze::InternalSettingsPtr::create();
        rule->setExceptionPattern(QStringLiteral("Example"));
        rule->setIsDialog(true);
        rule->setSystemForegroundColor(true);
        Breeze::ExceptionList({rule}).writeConfig(config);

        Breeze::ExceptionList restored;
        restored.readConfig(config);
        QCOMPARE(restored.get().size(), 1);
        QCOMPARE(restored.get().first()->exceptionPattern(), rule->exceptionPattern());
        QVERIFY(restored.get().first()->isDialog());
        QVERIFY(restored.get().first()->systemForegroundColor());

        QCOMPARE(config->groupList().size(), 1);
        const auto group = config->groupList().first();
        config->group(group).deleteEntry("SystemForegroundColor");
        Breeze::InternalSettings global;
        global.setSystemForegroundColor(true);
        QVERIFY(global.save());
        restored.readConfig(config);
        QVERIFY(restored.get().first()->systemForegroundColor());

        rule->setSystemForegroundColor(false);
        Breeze::ExceptionList({rule}).writeConfig(config);
        restored.readConfig(config);
        QVERIFY(!restored.get().first()->systemForegroundColor());

        Breeze::ExceptionList().writeConfig(config);
        restored.readConfig(config);
        QVERIFY(restored.get().isEmpty());
    }
};

int main(int argc, char **argv)
{
    QTemporaryDir config;
    if (!config.isValid())
        return 1;
    qputenv("XDG_CONFIG_HOME", config.path().toUtf8());
    qputenv("XDG_CONFIG_DIRS", config.filePath("system").toUtf8());
    qputenv("QT_QPA_PLATFORM", "offscreen");
    // Saving the KCM sends a reload signal to KWin on the session bus.
    qputenv("DBUS_SESSION_BUS_ADDRESS", "disabled:");
    QApplication app(argc, argv);
#ifdef DECORATION_PATH
    const QString directory = config.filePath("org.kde.kdecoration3");
    const QFileInfo plugin(QStringLiteral(DECORATION_PATH));
    if (!QDir().mkpath(directory) || !QFile::link(plugin.filePath(), directory + '/' + plugin.fileName()))
        return 1;
    QCoreApplication::addLibraryPath(config.path());
#endif
    DecorationTest test;
    return QTest::qExec(&test, argc, argv);
}

#include "decorationtest.moc"
