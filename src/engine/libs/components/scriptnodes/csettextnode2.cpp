#ifdef LEQ_BOTH
#include "engine/libs/script/leq_menu.h"
#endif
#include "engine/libs/components/scriptnodes/csettextnode2.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetText2Node::CSetText2Node() {}

namespace NRadEngine {
void CSetText2Node::Enter(const SSetText2NodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    SComponentNodeUtils::ComponentHandle<CCanvasUICS>(*context, handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode (SetText2Node) can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
        return;
    }
    CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
    cs->SetText(handle.Component(), data.uiitemname, data.text.Ascii());
#ifdef LEQ_BOTH
    ::NLeq::MenuText(context->script->name, handle.ComponentSystem<CCanvasUICS>(), handle.Component(), data.uiitemname, data.text.Ascii());
#endif
}
}

void NRadEngine::CSetText2Node::Exit(const ::NRadEngine::SSetText2NodeData &) {}
unsigned int NRadEngine::CSetText2Node::Update(const ::NRadEngine::SSetText2NodeData &) { return 0; }
