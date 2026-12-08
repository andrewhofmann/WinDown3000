#include <gtest/gtest.h>
#include <QApplication>
#include <QComboBox>
#include <QLabel>
#include <QStandardPaths>
#include "Preferences.h"
#include "PreferencesDialog.h"
#include "UserDataDir.h"

class PreferencesDialogTest : public ::testing::Test {
protected:
    void SetUp() override {
        prefs = new Preferences();
        savedTheme = prefs->editorStyleName();
        savedStyle = prefs->htmlStyleName();
    }
    void TearDown() override {
        delete dialog;
        prefs->setEditorStyleName(savedTheme);
        prefs->setHtmlStyleName(savedStyle);
        delete prefs;
    }

    // The lists are filled when the dialog is created, so write user files first
    void createDialog() { dialog = new PreferencesDialog(prefs); }

    QComboBox *editorTheme() { return comboBox("Editor theme:"); }
    QComboBox *previewTheme() { return comboBox("CSS theme:"); }

    QComboBox *comboBox(const QString &labelText) {
        for (auto *label : dialog->findChildren<QLabel *>()) {
            // QFormLayout makes each field the buddy of its label
            if (label->text() == labelText)
                return qobject_cast<QComboBox *>(label->buddy());
        }
        return nullptr;
    }

    static QStringList items(const QComboBox *combo) {
        QStringList result;
        for (int i = 0; combo && i < combo->count(); i++)
            result.append(combo->itemText(i));
        return result;
    }

    UserDataDir userData;
    Preferences *prefs = nullptr;
    PreferencesDialog *dialog = nullptr;
    QString savedTheme;
    QString savedStyle;
};

// ---------------------------------------------------------------------------
// Bundled themes
// ---------------------------------------------------------------------------
TEST_F(PreferencesDialogTest, ListsBundledEditorThemes) {
    createDialog();
    const QStringList themes = items(editorTheme());
    for (const char *name : {
             "Alucard", "Dracula",
             "Mou Fresh Air", "Mou Fresh Air+",
             "Mou Night", "Mou Night+",
             "Mou Paper", "Mou Paper+",
             "Nord (Dark)", "Nord (Light)",
             "Solarized (Dark)", "Solarized (Dark)+",
             "Solarized (Light)", "Solarized (Light)+",
             "Tomorrow", "Tomorrow+", "Tomorrow Blue",
             "Writer", "Writer+"}) {
        EXPECT_TRUE(themes.contains(QString(name))) << name;
    }
}

TEST_F(PreferencesDialogTest, ListsBundledPreviewStyles) {
    createDialog();
    const QStringList styles = items(previewTheme());
    for (const char *name : {
             "Alucard", "Dracula",
             "Clearness", "Clearness Dark",
             "GitHub", "GitHub2", "GitHub-2020", "GitHub Tomorrow",
             "Nord (Dark)", "Nord (Light)",
             "Solarized (Dark)", "Solarized (Light)"}) {
        EXPECT_TRUE(styles.contains(QString(name))) << name;
    }
}

// ---------------------------------------------------------------------------
// User themes
// ---------------------------------------------------------------------------
TEST_F(PreferencesDialogTest, ListsUserThemes) {
    ASSERT_TRUE(userData.write("Themes/My Theme.style", "editor\nbackground: abcdef\n"));
    ASSERT_TRUE(userData.write("Styles/My Style.css", "body { color: #abcdef; }"));
    createDialog();
    EXPECT_TRUE(items(editorTheme()).contains(QString("My Theme")));
    EXPECT_TRUE(items(previewTheme()).contains(QString("My Style")));
}

TEST_F(PreferencesDialogTest, IgnoresOtherFilesInUserFolders) {
    ASSERT_TRUE(userData.write("Themes/notes.txt", "not a theme"));
    ASSERT_TRUE(userData.write("Styles/notes.txt", "not a style"));
    createDialog();
    EXPECT_TRUE(items(editorTheme()).filter("notes").isEmpty());
    EXPECT_TRUE(items(previewTheme()).filter("notes").isEmpty());
}

TEST_F(PreferencesDialogTest, UserThemeWithBundledNameListedOnce) {
    const QString name = "Solarized (Light)";
    ASSERT_TRUE(userData.write("Themes/" + name + ".style", "editor\nbackground: abcdef\n"));
    ASSERT_TRUE(userData.write("Styles/" + name + ".css", "body { color: #abcdef; }"));
    createDialog();
    EXPECT_EQ(items(editorTheme()).count(name), 1);
    EXPECT_EQ(items(previewTheme()).count(name), 1);
}

TEST_F(PreferencesDialogTest, SelectsCurrentUserTheme) {
    ASSERT_TRUE(userData.write("Themes/My Theme.style", "editor\nbackground: abcdef\n"));
    ASSERT_TRUE(userData.write("Styles/My Style.css", "body { color: #abcdef; }"));
    prefs->setEditorStyleName("My Theme");
    prefs->setHtmlStyleName("My Style");
    createDialog();
    ASSERT_TRUE(editorTheme() && previewTheme());
    EXPECT_EQ(editorTheme()->currentText(), "My Theme");
    EXPECT_EQ(previewTheme()->currentText(), "My Style");
}

int main(int argc, char **argv) {
    QStandardPaths::setTestModeEnabled(true); // stay out of the real AppData
    Q_INIT_RESOURCE(windown3000);             // bundled themes
    QApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
