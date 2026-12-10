#ifndef _ONBUPGRADER_H
#define _ONBUPGRADER_H

#include "objnetmaster.h"
#ifndef QT_CORE_LIB
#include "core/application.h"
#endif

#ifdef QT_CORE_LIB
typedef QTimer Timer;
#endif

namespace Objnet
{

#ifdef QT_CORE_LIB
class OnbUpgrader : public QObject
{
    Q_OBJECT    
#else
class OnbUpgrader
{
#endif
public:
    #pragma pack(push,1)
    struct AppInfo
    {
        char pre[12];
        uint32_t cid;
        unsigned short ver;
        unsigned short pageSize;
        uint32_t length;
        uint32_t checksum;
        char timestamp[25];
        const std::string versionString() const
        {
            char buf[32];
            snprintf(buf, sizeof(buf), "v%d.%d / %s", ver >> 8, ver & 0xFF, timestamp);
            return buf;
        }
    };
    #pragma pack(pop)

private:
    ObjnetMaster *mMaster;
    Timer *mTimer;
    std::map<unsigned char, bool> mDevices;
    typedef std::map<unsigned char, bool>::iterator DevIterator;
    
//    ByteArray mBin;
    const unsigned char *mData;
    AppInfo mInfo;
    int mAppinfoIdx;
    enum {sIdle, sScan, sReady, sStarted, sSetPage, sWork, sTransferPage, sEndPage, sFinish, sError} mState;
    int mScanRetries = 0;
    int mNetAddress = 0;
    int mSize, mPageSize;
    int mCount, mCurBytes;
    bool mPageDone, mPageTransferred, mPageRepeat;
    uint32_t mClass;
    int mChunkSize = 0;
    
    static std::string _number(int num, bool hex=false);
    void _internal_log(std::string) {}

    void sendUpgradeRequest();
    
    void sendMessageToDevices(SvcOID oid, const ByteArray &ba = ByteArray());
    void sendMessageToUnreadyDevices(SvcOID oid, const ByteArray &ba = ByteArray());
    void setPage(int page);
    void clearReady();
    bool isAllReady();

#ifdef QT_CORE_LIB
private slots:
#endif
    void onTimer();
    void onMessage(const CommonMessage &msg);
  
public:
    OnbUpgrader(ObjnetMaster *master);
    ~OnbUpgrader();
    
    static bool checkClass(const void *firmware, int size, uint32_t cid);
    static uint32_t getClassId(const ByteArray &ba);
    static const AppInfo *findAppInfo(const ByteArray &ba);
    void setChunkSize(int sz=0) {mChunkSize = sz;}
    
    void load(const void *firmware, int size);
    void scan(unsigned char netaddr=0);
    void start();
    void stop();
    
    int progress() const {return mSize? mCount * 100 / mSize: 0;}
    int pageCount() const {return mSize / mPageSize;}
//    const AppInfo *firmwareInfo() const {return &mInfo;}
    std::string getFirmwareInfo() const;
    
    bool isIdle() const {return mState == sIdle;}
    bool isReady() const {return mState == sReady;}
    int deviceCount() const {return mDevices.size();}
    
//    Closure<void(std::string)> logEvent;
    std::function<void(std::string)> logEvent;

#ifdef QT_CORE_LIB
signals:
    void progressChanged(int percent);
    void finished();
#else
    NotifyEvent onFinish;
#endif
};

}

#endif
