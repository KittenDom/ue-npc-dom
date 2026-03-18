// Copyright @subajat1 2026.

#pragma once

#include "HttpFwd.h"
#include "Editor/Blutility/Classes/EditorUtilityWidget.h"
#include "Interfaces/IHttpRequest.h"

#include "BeanBlackboardWatchWidget.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBlackboardDataReceived, const TArray<struct FBeanAIBlackboardData>&, aiBlackboardData, const FString&, errorMessage);

/**
 * 
 */
UCLASS()
class UBeanBlackboardWatchWidget : public UEditorUtilityWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	void RequestBlackboardData();
	void OnReceivedResponseBlackboardData(FHttpRequestPtr request, FHttpResponsePtr response, bool bSuccess) const;

	// UI component's delegate handlers
private:
	void OnPostPIEStartedHandle(const bool bIsSimulating);
	void OnEndPIEHandle(const bool bIsSimulating);

	// void OnBlackboardWatchRequest();
	bool OnBlackboardWatchRequest(float deltaTime);

	UFUNCTION()
	void OnButtonDebugClicked();
	UFUNCTION()
	void OnButtonDebug2Clicked();

private:
	UPROPERTY(BlueprintAssignable, Category="AI Debug")
	FOnBlackboardDataReceived OnDataReceived;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<class UTextBlock> textDebug = nullptr;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<class URichTextBlock> rtDebug = nullptr;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<class UEditorUtilityButton> buttonDebug = nullptr;
	
	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<class UEditorUtilityButton> buttonDebug2 = nullptr;

private:
	FHttpRequestCompleteDelegate requestCompleteDelegate;

	FTSTicker::FDelegateHandle blackboardWatchTickerHandle;

	// flags
private:
	UPROPERTY()
	bool bBlackboardWatchActive = false;
};
