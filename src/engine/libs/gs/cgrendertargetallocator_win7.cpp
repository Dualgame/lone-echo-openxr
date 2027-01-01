#include "engine/libs/gs/cgrendertargetallocator.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "gs/leq_backend.h"
namespace NRadEngine {
void CGRenderTargetAllocator::CreatePool(SPool &pool, CAllocator &alloc, unsigned __int64 size) { LEQ_TO_VK(CreatePool_Vk(pool, alloc, size)); pool = SPool(); }
}

namespace NRadEngine {
void CGRenderTargetAllocator::DestroyPool(SPool &pool, CAllocator &alloc) { LEQ_TO_VK(DestroyPool_Vk(pool, alloc)); pool = SPool(); }
}
