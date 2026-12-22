#ifndef MUSESCORE_ANDROID_CORE_ALL_H
#define MUSESCORE_ANDROID_CORE_ALL_H

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <map>
#include <set>
#include <deque>
#include <array>
#include <functional>
#include <memory>

#include <QtCore>
#include <QtGui>
#include <QtWidgets>
#include <QtXml>
#include <QtXmlPatterns>
#include <QtSvg>
#include <QtNetwork>
#include <QtConcurrent>
#include <QtPrintSupport>

#include <QComboBox>
#include <QMap>
#include <QSet>
#include <QVariant>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>

#ifndef NDEBUG
#define ABORTN(n) { static int k = 0; ++k; if (k == (n)) std::abort(); }
#else
#define ABORTN(a)
#endif

#endif
