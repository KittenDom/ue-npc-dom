#pragma once

#include "Modules/ModuleManager.h"

class FFolksModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
