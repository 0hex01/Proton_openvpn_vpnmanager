/****************************************************************************
** Meta object code from reading C++ file 'vpnmanager.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../src/vpnmanager.h"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'vpnmanager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_VPNManager_t {
    uint offsetsAndSizes[88];
    char stringdata0[11];
    char stringdata1[23];
    char stringdata2[1];
    char stringdata3[16];
    char stringdata4[6];
    char stringdata5[15];
    char stringdata6[7];
    char stringdata7[14];
    char stringdata8[6];
    char stringdata9[21];
    char stringdata10[19];
    char stringdata11[11];
    char stringdata12[9];
    char stringdata13[16];
    char stringdata14[6];
    char stringdata15[17];
    char stringdata16[8];
    char stringdata17[17];
    char stringdata18[18];
    char stringdata19[8];
    char stringdata20[17];
    char stringdata21[18];
    char stringdata22[9];
    char stringdata23[21];
    char stringdata24[11];
    char stringdata25[15];
    char stringdata26[23];
    char stringdata27[26];
    char stringdata28[25];
    char stringdata29[15];
    char stringdata30[10];
    char stringdata31[8];
    char stringdata32[14];
    char stringdata33[19];
    char stringdata34[20];
    char stringdata35[18];
    char stringdata36[24];
    char stringdata37[16];
    char stringdata38[22];
    char stringdata39[13];
    char stringdata40[11];
    char stringdata41[10];
    char stringdata42[14];
    char stringdata43[6];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_VPNManager_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_VPNManager_t qt_meta_stringdata_VPNManager = {
    {
        QT_MOC_LITERAL(0, 10),  // "VPNManager"
        QT_MOC_LITERAL(11, 22),  // "connectionStateChanged"
        QT_MOC_LITERAL(34, 0),  // ""
        QT_MOC_LITERAL(35, 15),  // "ConnectionState"
        QT_MOC_LITERAL(51, 5),  // "state"
        QT_MOC_LITERAL(57, 14),  // "outputReceived"
        QT_MOC_LITERAL(72, 6),  // "output"
        QT_MOC_LITERAL(79, 13),  // "errorOccurred"
        QT_MOC_LITERAL(93, 5),  // "error"
        QT_MOC_LITERAL(99, 20),  // "credentialsRequested"
        QT_MOC_LITERAL(120, 18),  // "fastestServerFound"
        QT_MOC_LITERAL(139, 10),  // "serverPath"
        QT_MOC_LITERAL(150, 8),  // "pingTime"
        QT_MOC_LITERAL(159, 15),  // "pingTestStarted"
        QT_MOC_LITERAL(175, 5),  // "total"
        QT_MOC_LITERAL(181, 16),  // "pingTestProgress"
        QT_MOC_LITERAL(198, 7),  // "current"
        QT_MOC_LITERAL(206, 16),  // "pingTestFinished"
        QT_MOC_LITERAL(223, 17),  // "QMap<QString,int>"
        QT_MOC_LITERAL(241, 7),  // "results"
        QT_MOC_LITERAL(249, 16),  // "onProcessStarted"
        QT_MOC_LITERAL(266, 17),  // "onProcessFinished"
        QT_MOC_LITERAL(284, 8),  // "exitCode"
        QT_MOC_LITERAL(293, 20),  // "QProcess::ExitStatus"
        QT_MOC_LITERAL(314, 10),  // "exitStatus"
        QT_MOC_LITERAL(325, 14),  // "onProcessError"
        QT_MOC_LITERAL(340, 22),  // "QProcess::ProcessError"
        QT_MOC_LITERAL(363, 25),  // "onReadyReadStandardOutput"
        QT_MOC_LITERAL(389, 24),  // "onReadyReadStandardError"
        QT_MOC_LITERAL(414, 14),  // "onPingFinished"
        QT_MOC_LITERAL(429, 9),  // "QProcess*"
        QT_MOC_LITERAL(439, 7),  // "process"
        QT_MOC_LITERAL(447, 13),  // "onPingTimeout"
        QT_MOC_LITERAL(461, 18),  // "startNextPingBatch"
        QT_MOC_LITERAL(480, 19),  // "processPingFinished"
        QT_MOC_LITERAL(500, 17),  // "processPingOutput"
        QT_MOC_LITERAL(518, 23),  // "processAllPingsComplete"
        QT_MOC_LITERAL(542, 15),  // "cleanupPingTest"
        QT_MOC_LITERAL(558, 21),  // "getHostnameFromConfig"
        QT_MOC_LITERAL(580, 12),  // "Disconnected"
        QT_MOC_LITERAL(593, 10),  // "Connecting"
        QT_MOC_LITERAL(604, 9),  // "Connected"
        QT_MOC_LITERAL(614, 13),  // "Disconnecting"
        QT_MOC_LITERAL(628, 5)   // "Error"
    },
    "VPNManager",
    "connectionStateChanged",
    "",
    "ConnectionState",
    "state",
    "outputReceived",
    "output",
    "errorOccurred",
    "error",
    "credentialsRequested",
    "fastestServerFound",
    "serverPath",
    "pingTime",
    "pingTestStarted",
    "total",
    "pingTestProgress",
    "current",
    "pingTestFinished",
    "QMap<QString,int>",
    "results",
    "onProcessStarted",
    "onProcessFinished",
    "exitCode",
    "QProcess::ExitStatus",
    "exitStatus",
    "onProcessError",
    "QProcess::ProcessError",
    "onReadyReadStandardOutput",
    "onReadyReadStandardError",
    "onPingFinished",
    "QProcess*",
    "process",
    "onPingTimeout",
    "startNextPingBatch",
    "processPingFinished",
    "processPingOutput",
    "processAllPingsComplete",
    "cleanupPingTest",
    "getHostnameFromConfig",
    "Disconnected",
    "Connecting",
    "Connected",
    "Disconnecting",
    "Error"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_VPNManager[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      21,   14, // methods
       0,    0, // properties
       1,  201, // enums/sets
       0,    0, // constructors
       0,       // flags
       8,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  140,    2, 0x06,    1 /* Public */,
       5,    1,  143,    2, 0x06,    3 /* Public */,
       7,    1,  146,    2, 0x06,    5 /* Public */,
       9,    0,  149,    2, 0x06,    7 /* Public */,
      10,    2,  150,    2, 0x06,    8 /* Public */,
      13,    1,  155,    2, 0x06,   11 /* Public */,
      15,    2,  158,    2, 0x06,   13 /* Public */,
      17,    1,  163,    2, 0x06,   16 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      20,    0,  166,    2, 0x08,   18 /* Private */,
      21,    2,  167,    2, 0x08,   19 /* Private */,
      25,    1,  172,    2, 0x08,   22 /* Private */,
      27,    0,  175,    2, 0x08,   24 /* Private */,
      28,    0,  176,    2, 0x08,   25 /* Private */,
      29,    3,  177,    2, 0x08,   26 /* Private */,
      32,    0,  184,    2, 0x08,   30 /* Private */,
      33,    0,  185,    2, 0x08,   31 /* Private */,
      34,    2,  186,    2, 0x08,   32 /* Private */,
      35,    2,  191,    2, 0x08,   35 /* Private */,
      36,    0,  196,    2, 0x08,   38 /* Private */,
      37,    0,  197,    2, 0x08,   39 /* Private */,
      38,    1,  198,    2, 0x08,   40 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Int,   11,   12,
    QMetaType::Void, QMetaType::Int,   14,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   16,   14,
    QMetaType::Void, 0x80000000 | 18,   19,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, 0x80000000 | 23,   22,   24,
    QMetaType::Void, 0x80000000 | 26,    8,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 30, QMetaType::Int, 0x80000000 | 23,   31,   22,   24,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Int,   11,   22,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   11,    6,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::QString, QMetaType::QString,   11,

 // enums: name, alias, flags, count, data
       3,    3, 0x2,    5,  206,

 // enum data: key, value
      39, uint(VPNManager::ConnectionState::Disconnected),
      40, uint(VPNManager::ConnectionState::Connecting),
      41, uint(VPNManager::ConnectionState::Connected),
      42, uint(VPNManager::ConnectionState::Disconnecting),
      43, uint(VPNManager::ConnectionState::Error),

       0        // eod
};

Q_CONSTINIT const QMetaObject VPNManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_VPNManager.offsetsAndSizes,
    qt_meta_data_VPNManager,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_VPNManager_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<VPNManager, std::true_type>,
        // method 'connectionStateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<ConnectionState, std::false_type>,
        // method 'outputReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'errorOccurred'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'credentialsRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'fastestServerFound'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'pingTestStarted'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'pingTestProgress'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'pingTestFinished'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QMap<QString,int> &, std::false_type>,
        // method 'onProcessStarted'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onProcessFinished'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QProcess::ExitStatus, std::false_type>,
        // method 'onProcessError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QProcess::ProcessError, std::false_type>,
        // method 'onReadyReadStandardOutput'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onReadyReadStandardError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onPingFinished'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QProcess *, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QProcess::ExitStatus, std::false_type>,
        // method 'onPingTimeout'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'startNextPingBatch'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'processPingFinished'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'processPingOutput'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'processAllPingsComplete'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'cleanupPingTest'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'getHostnameFromConfig'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>
    >,
    nullptr
} };

void VPNManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<VPNManager *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->connectionStateChanged((*reinterpret_cast< std::add_pointer_t<ConnectionState>>(_a[1]))); break;
        case 1: _t->outputReceived((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->errorOccurred((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->credentialsRequested(); break;
        case 4: _t->fastestServerFound((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 5: _t->pingTestStarted((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->pingTestProgress((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 7: _t->pingTestFinished((*reinterpret_cast< std::add_pointer_t<QMap<QString,int>>>(_a[1]))); break;
        case 8: _t->onProcessStarted(); break;
        case 9: _t->onProcessFinished((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QProcess::ExitStatus>>(_a[2]))); break;
        case 10: _t->onProcessError((*reinterpret_cast< std::add_pointer_t<QProcess::ProcessError>>(_a[1]))); break;
        case 11: _t->onReadyReadStandardOutput(); break;
        case 12: _t->onReadyReadStandardError(); break;
        case 13: _t->onPingFinished((*reinterpret_cast< std::add_pointer_t<QProcess*>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QProcess::ExitStatus>>(_a[3]))); break;
        case 14: _t->onPingTimeout(); break;
        case 15: _t->startNextPingBatch(); break;
        case 16: _t->processPingFinished((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 17: _t->processPingOutput((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 18: _t->processAllPingsComplete(); break;
        case 19: _t->cleanupPingTest(); break;
        case 20: { QString _r = _t->getHostnameFromConfig((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 13:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QProcess* >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (VPNManager::*)(ConnectionState );
            if (_t _q_method = &VPNManager::connectionStateChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (VPNManager::*)(const QString & );
            if (_t _q_method = &VPNManager::outputReceived; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (VPNManager::*)(const QString & );
            if (_t _q_method = &VPNManager::errorOccurred; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (VPNManager::*)();
            if (_t _q_method = &VPNManager::credentialsRequested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (VPNManager::*)(const QString & , int );
            if (_t _q_method = &VPNManager::fastestServerFound; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (VPNManager::*)(int );
            if (_t _q_method = &VPNManager::pingTestStarted; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (VPNManager::*)(int , int );
            if (_t _q_method = &VPNManager::pingTestProgress; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (VPNManager::*)(const QMap<QString,int> & );
            if (_t _q_method = &VPNManager::pingTestFinished; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
    }
}

const QMetaObject *VPNManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *VPNManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_VPNManager.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int VPNManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 21)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 21;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 21)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 21;
    }
    return _id;
}

// SIGNAL 0
void VPNManager::connectionStateChanged(ConnectionState _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void VPNManager::outputReceived(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void VPNManager::errorOccurred(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void VPNManager::credentialsRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void VPNManager::fastestServerFound(const QString & _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void VPNManager::pingTestStarted(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void VPNManager::pingTestProgress(int _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void VPNManager::pingTestFinished(const QMap<QString,int> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
