// Copyright @subajat1 2026.


#include "BeanBlackboardWatchWidget.h"

#include "AIPackageWatchSettings.h"
#include "BeanRequestUtil.h"
#include "EditorUtilityWidgetComponents.h"
#include "HttpModule.h"
#include "Components/Button.h"
#include "Components/RichTextBlock.h"
#include "Components/TextBlock.h"
#include "Interfaces/IHttpResponse.h"

void UBeanBlackboardWatchWidget::NativeConstruct()
{
	Super::NativeConstruct();

	FEditorDelegates::PostPIEStarted.AddUObject(this, &ThisClass::OnPostPIEStartedHandle);
	FEditorDelegates::EndPIE.AddUObject(this, &ThisClass::OnEndPIEHandle);

	if (buttonDebug)
	{
		buttonDebug->OnClicked.AddDynamic(this, &ThisClass::OnButtonDebugClicked);
	}

	if (buttonDebug2)
	{
		buttonDebug2->OnClicked.AddDynamic(this, &ThisClass::OnButtonDebug2Clicked);
	}

	blackboardWatchTickerHandle = FTSTicker::GetCoreTicker().AddTicker(
		FTickerDelegate::CreateUObject(this, &ThisClass::OnBlackboardWatchRequest),
		GetDefault<UAIPackageWatchSettings>()->UpdateIntervalSecs);

	requestCompleteDelegate.BindUObject(this, &ThisClass::OnReceivedResponseBlackboardData);
}

void UBeanBlackboardWatchWidget::NativeDestruct()
{
	FEditorDelegates::PostPIEStarted.RemoveAll(this);
	FEditorDelegates::EndPIE.RemoveAll(this);

	if (buttonDebug)
	{
		buttonDebug->OnClicked.RemoveAll(this);
	}

	FTSTicker::GetCoreTicker().RemoveTicker(blackboardWatchTickerHandle);

	Super::NativeDestruct();
}

void UBeanBlackboardWatchWidget::RequestBlackboardData()
{
	UBeanRequestUtil::ComposeRequestRemoteObjectCall(
		GetDefault<UAIPackageWatchSettings>()->AIDebugSystemObjectPath,
		TEXT("GetAllActiveBlackboardData"),
		requestCompleteDelegate);
}

void UBeanBlackboardWatchWidget::OnReceivedResponseBlackboardData(FHttpRequestPtr request, FHttpResponsePtr response, bool bSuccess) const
{
	if (rtDebug)
	{
		rtDebug->SetText(FText::FromString(response.Get()->GetContentAsString()));
	}

	// TArray<FBeanAIBlackboardData&> aiBlackboardData;
	// const FString errorMessage = TEXT("");
	// OnDataReceived.Broadcast(aiBlackboardData, errorMessage);
}

void UBeanBlackboardWatchWidget::OnPostPIEStartedHandle(const bool bIsSimulating)
{
}

void UBeanBlackboardWatchWidget::OnEndPIEHandle(const bool bIsSimulating)
{
}

bool UBeanBlackboardWatchWidget::OnBlackboardWatchRequest(float deltaTime)
{
	if (bBlackboardWatchActive)
	{
		RequestBlackboardData();
		return true;
	}

	return true;
}

void UBeanBlackboardWatchWidget::OnButtonDebugClicked()
{
	bBlackboardWatchActive = !bBlackboardWatchActive;
	textDebug->SetText(bBlackboardWatchActive ? FText::FromString(TEXT("Active")) : FText::FromString(TEXT("Inactive")));
}

void UBeanBlackboardWatchWidget::OnButtonDebug2Clicked()
{
	const UAIPackageWatchSettings* setting = GetDefault<UAIPackageWatchSettings>();
	const FString url = FString::Printf(TEXT("%s:%d/remote/object/call"), *setting->Host, setting->Port);

	TSharedPtr<FJsonObject> body = MakeShared<FJsonObject>();
	body->SetStringField(TEXT("objectPath"), setting->AIDebugSystemObjectPath);
	body->SetStringField(TEXT("functionName"), TEXT("GetAllActiveBlackboardData"));
	body->SetObjectField(TEXT("parameters"), MakeShared<FJsonObject>());

	FString payload;
	TSharedRef<TJsonWriter<>> writer = TJsonWriterFactory<>::Create(&payload);
	FJsonSerializer::Serialize(body.ToSharedRef(), writer);

	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> request = FHttpModule::Get().CreateRequest();
	request->SetURL(url);
	request->SetVerb(TEXT("PUT"));
	request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	request->SetContentAsString(payload);
	request->OnProcessRequestComplete().BindUObject(this, &ThisClass::OnReceivedResponseBlackboardData);
	request->ProcessRequest();

	UE_LOG(LogTemp, Log, TEXT("AIBlackboardDebug: Fetching from %s"), *url);
}
