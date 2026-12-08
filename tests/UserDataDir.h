#pragma once

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QString>

/// Stand-in for the user's app data folder. Starts out empty and is removed
/// again when the test finishes.
class UserDataDir
{
public:
    UserDataDir()
    {
        // This class deletes the folder, so make sure it is never the real one
        QStandardPaths::setTestModeEnabled(true);
        m_dir.setPath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
        m_dir.removeRecursively();
    }
    ~UserDataDir() { m_dir.removeRecursively(); }

    /// Write a file such as "Themes/Name.style", creating its folder if needed.
    bool write(const QString &relativePath, const QByteArray &content)
    {
        QFile file(m_dir.filePath(relativePath));
        return m_dir.mkpath(QFileInfo(relativePath).path())
            && file.open(QIODevice::WriteOnly)
            && file.write(content) == content.size();
    }

private:
    QDir m_dir;
};
