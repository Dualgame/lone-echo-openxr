#pragma once

namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame {
struct SR14AcknowledgementFlags {
public:
    static const ::NRadEngine::CSymbol64 kAcknowledgementFlagList[5];
    static unsigned int GetFlagBitFromFlagName(::NRadEngine::CSymbol64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AcknowledgementFlags) == 1, "sizeof NRadEngine::NRadGame::SR14AcknowledgementFlags");
