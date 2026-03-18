// Copyright @subajat1 2026.


#include "BeanRequestUtil.h"

#include "AIPackageWatchSettings.h"
#include "HttpModule.h"

UWorld* UBeanRequestUtil::GetCurrentWorld(const bool bAllowedPIE)
{
	return nullptr;
}

void UBeanRequestUtil::ComposeRequestRemoteObjectCall(const FString& objectPath, const FString& functionName, const FHttpRequestCompleteDelegate& onCompletedRequestCallback)
{
	const UAIPackageWatchSettings* setting = GetDefault<UAIPackageWatchSettings>();
	const FString url = FString::Printf(TEXT("%s:%d/remote/object/call"), *setting->Host, setting->Port);

	TSharedPtr<FJsonObject> body = MakeShared<FJsonObject>();
	body->SetStringField(TEXT("objectPath"), objectPath);
	body->SetStringField(TEXT("functionName"), functionName);
	body->SetObjectField(TEXT("parameters"), MakeShared<FJsonObject>());

	FString payload;
	TSharedRef<TJsonWriter<>> writer = TJsonWriterFactory<>::Create(&payload);
	FJsonSerializer::Serialize(body.ToSharedRef(), writer);

	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> request = FHttpModule::Get().CreateRequest();
	request->SetURL(url);
	request->SetVerb(TEXT("PUT"));
	request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	request->SetContentAsString(payload);
	request->OnProcessRequestComplete() = onCompletedRequestCallback;
	request->ProcessRequest();

	UE_LOG(LogTemp, Log, TEXT("AIBlackboardDebug: Fetching from %s"), *url);
}
