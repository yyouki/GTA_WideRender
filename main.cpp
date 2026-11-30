#include <mod/amlmod.h>
#include <mod/logger.h>
#include "isautils.h"
#define sizeofA(__aVar)  ((int)(sizeof(__aVar)/sizeof(__aVar[0])))

MYMOD(net.rusjj.widerender, Wide Render, 1.0, RusJJ)
NEEDGAME(com.rockstargames.gtasa)
BEGIN_DEPLIST()
    ADD_DEPENDENCY_VER(net.rusjj.aml, 1.2.1)
    // SAUtils registers the settings interface during preload. Require it so
    // AML loads it before this mod's OnModLoad callback.
    ADD_DEPENDENCY_VER(net.rusjj.gtasa.utils, 1.4.0)
END_DEPLIST()

void *hGTASA;
ISAUtils* sautils;

const char* yesnoSwitch[2] = 
{
    "FEM_NO",
    "FEM_YES"
};
const char* AspectRatioNames[] =
{
    "Auto (default)",
    "3:2",
    "4:3",
    "5:4",
    "16:9",
    "16:10",
    "21:9",
    "32:9",
};
const float AspectRatios[sizeofA(AspectRatioNames)] =
{
    0,
    3.0f / 2.0f,
    4.0f / 3.0f,
    5.0f / 4.0f,
    16.0f / 9.0f,
    16.0f / 10.0f,
    21.0f / 9.0f,
    32.0f / 9.0f,
};
int currentAspect = 0;
const int maxEls = sizeofA(AspectRatioNames)-1;

int bCorrectAspect = 1;

DECL_HOOKv(CameraSize, void* camera, void* rect, float unk, float aspect)
{
    float newaspect = AspectRatios[currentAspect];
    if(newaspect == 0)
    {
        CameraSize(camera, rect, unk, aspect);
    }
    else
    {
        CameraSize(camera, rect, unk, bCorrectAspect!=0 ? aspect / newaspect : newaspect);
    }
}

void OnARChange(int oldVal, int newVal, void* data)
{
    clampint(0, maxEls, &newVal);
    currentAspect = newVal;
    aml->MLSSetInt("ASPCTVL", newVal);
}
void OnARCorrectionChange(int oldVal, int newVal, void* data)
{
    clampint(0, 1, &newVal);
    bCorrectAspect = newVal;
    aml->MLSSetInt("ASPCTCR", newVal);
}

extern "C" void OnModPreLoad()
{
    logger->SetTag("WideRender");
}

extern "C" void OnModLoad()
{
    hGTASA = aml->GetLibHandle("libGTASA.so");
    if(!hGTASA)
    {
        logger->Error("Cannot find libGTASA.so; settings were not registered.");
        return;
    }

    sautils = (ISAUtils*)GetInterface("SAUtils");
    if(!sautils)
    {
        logger->Error("SAUtils interface is unavailable. Check that the matching 64-bit SAUtils mod is installed.");
        return;
    }

    aml->MLSGetInt("ASPCTVL", &currentAspect); clampint(0, maxEls, &currentAspect);
    aml->MLSGetInt("ASPCTCR", &bCorrectAspect); clampint(0, 1, &bCorrectAspect);

    const int aspectSettingId = sautils->AddClickableItem(
        eTypeOfSettings::SetType_Display, "Aspect Ratio",
        currentAspect, 0, maxEls, AspectRatioNames, OnARChange, NULL
    );
    const int correctionSettingId = sautils->AddClickableItem(
        eTypeOfSettings::SetType_Display, "Correct Aspect Ratio",
        bCorrectAspect, 0, 1, yesnoSwitch, OnARCorrectionChange, NULL
    );

    if(aspectSettingId < 0 || correctionSettingId < 0)
    {
        logger->Error("SAUtils could not allocate WideRender settings (Aspect Ratio=%d, Correct Aspect Ratio=%d).",
            aspectSettingId, correctionSettingId);
    }
    else
    {
        logger->Info("Registered WideRender settings (Aspect Ratio=%d, Correct Aspect Ratio=%d).",
            aspectSettingId, correctionSettingId);
    }

    HOOKSYM(CameraSize, hGTASA, "_Z10CameraSizeP8RwCameraP6RwRectff");
}
