#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "engine/libs/audio/wwise/cwwiseaudioinputcallbackregistry.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/threading/cspinlocker.h"
#include <AK/SoundEngine/Common/AkCommonDefs.h>
#include <AK/SoundEngine/Common/AkSpeakerConfig.h>
namespace NRadEngine {
void CWwiseAudioInputCallbackRegistry::AkExecCallback(unsigned RAD_LONG in_playingID, AkAudioBuffer *io_pBufferOut) {
    io_pBufferOut->uValidFrames = 0;
    io_pBufferOut->eState = AK_Fail;
    CGlobal<CAudioInputCallbackRegistry> audioinput(0);
    RAD_ASSERT_LOG(audioinput.Valid());
    CSpinLocker l_(audioinput->Lock(), 0, 1);
    const CAudioInputCallback *cb = audioinput->Callback(in_playingID);
    if (!cb)
        return;
    io_pBufferOut->uValidFrames = uint16_((*cb)(io_pBufferOut->GetChannel(0), io_pBufferOut->MaxFrames()));
    if (io_pBufferOut->uValidFrames > 0)
        io_pBufferOut->eState = AK_DataReady;
    else
        io_pBufferOut->eState = AK_NoDataReady;
}
}

namespace NRadEngine {
void CWwiseAudioInputCallbackRegistry::AkGetFormatCallback(unsigned RAD_LONG playingid, AkAudioFormat &audioformat) {
    CGlobal<CAudioInputCallbackRegistry> audioinput(0);
    CSpinLocker locker(audioinput->Lock(), 0, 1);
    const SAudioInputFormat *format = audioinput->Format(playingid);
    if (!format)
        return;
    audioformat.SetAll(format->samplerate, AkChannelConfig(AK_SPEAKER_SETUP_MONO), format->bitspersample, format->bitspersample / 8, format->datatype, AK_INTERLEAVED);
    audioinput->SetReady(playingid);
}
}

namespace NRadEngine {
}
void SetAudioInputCallbacks(void (*)(unsigned RAD_LONG, AkAudioBuffer *), void (*)(unsigned RAD_LONG, AkAudioFormat &), float (*)(unsigned RAD_LONG) = nullptr);
namespace NRadEngine {
CWwiseAudioInputCallbackRegistry::CWwiseAudioInputCallbackRegistry(const CPresenceInit &init) : CAudioInputCallbackRegistry(init) { SetAudioInputCallbacks(AkExecCallback, AkGetFormatCallback); }
}
