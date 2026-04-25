#include "CardRuleService.h"
#include <cstdlib>

bool CardRuleService::canMatch(CardFaceType trayFace, CardFaceType candidateFace)
{
    if (trayFace == CFT_NONE || candidateFace == CFT_NONE)
    {
        return false;
    }

    int a = static_cast<int>(trayFace);
    int b = static_cast<int>(candidateFace);
    int diff = std::abs(a - b);

    // 需求：仅差 1，无花色限制，不做 A-K 环绕
    return diff == 1;
}