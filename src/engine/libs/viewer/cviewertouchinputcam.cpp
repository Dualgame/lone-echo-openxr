#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have

#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/viewer/cviewertouchinputcam.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/numerics/c2vector.h"
namespace NRadEngine {
void CViewerTouchInputCam::BindInput(CInputListener &listener) {
    listener.RemoveAllBindings();
    CTouchPadInputDevice &pad = CGlobal<CInputDeviceSet>::Instance()->TouchPad(0);
    if (!pad.Valid())
        return;
    listener.Bind(0, pad, 3);
    listener.Bind(1, pad, 4);
    listener.Bind(2, pad, 3);
    listener.Bind(3, pad, 4);
    listener.Bind(4, pad, 9);
    listener.Bind(5, pad, 10);
    listener.Bind(6, pad, 1);
    listener.Bind(7, pad, 2);
    listener.Bind(8, pad, 7);
    listener.Bind(9, pad, 8);
    listener.Bind(10, pad, 5);
    listener.Bind(11, pad, 11);
    touchidx = 0;
}

void CViewerTouchInputCam::HandleInput(CInputListener &listener) {
    if (touchidx == (unsigned __int64)-1)
        return;
    if (listener.Analog(10) > 1.1920929e-07f && listener.Analog(11) > 1.1920929e-07f) {
        C2Vector delta0(listener.Analog(2), listener.Analog(3));
        C2Vector delta1(listener.Analog(4), listener.Analog(5));
        float dot = C2Vector::Dot(delta0, delta1);
        if (dot < -1.0f) {
            C2Vector pos0(listener.Analog(6), listener.Analog(7));
            C2Vector pos1(listener.Analog(8), listener.Analog(9));
            float dist = (pos1 - pos0).Mag();
            if (ldist > 0.0f)
                Zoom(C2Vector(dist - ldist, 0.0f));
            ldist = dist;
        } else if (dot >= 0.0f) {
            ldist = -1.0f;
            C2Vector delta = (delta0 + delta1) / 2.0f;
            Pan(-delta * 0.75f);
        } else {
            ldist = -1.0f;
        }
    } else {
        ldist = -1.0f;
        C2Vector delta(listener.Analog(0) * 1.0f, listener.Analog(1) * 1.0f);
        Rotate(-delta);
    }
}

void CViewerTouchInputCam::Update(unsigned int active) {
    input.Refresh(1000);
    if (active)
        HandleInput(input);
    CViewerTrackballCam::Update(active);
}
}
#endif
