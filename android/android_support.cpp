#include <QLoggingCategory>
#include <QString>

#include "libmscore/undo.h"
#include "mscore/musescore.h"

namespace Ms {
// The desktop application normally supplies this build revision symbol.
// Keep a stable Android build identifier for score metadata.
QString revision = QStringLiteral("MuseScore-3.6.2-Android");
}

// The undo engine uses this category for diagnostic logging.
Q_LOGGING_CATEGORY(undoRedo, "undoRedo", QtCriticalMsg)
