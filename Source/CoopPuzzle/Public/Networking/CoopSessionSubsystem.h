#pragma once

#include "CoreMinimal.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "OnlineSessionSettings.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CoopSessionSubsystem.generated.h"

UCLASS()
class COOPPUZZLE_API UCoopSessionSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Sessions")
    void HostSession(int32 PublicConnections = 4);

    UFUNCTION(BlueprintCallable, Category="Sessions")
    void FindAndJoinSession();

private:
    IOnlineSessionPtr GetSessionInterface() const;

    TSharedPtr<FOnlineSessionSearch> ActiveSearch;

    FDelegateHandle CreateSessionHandle;
    FDelegateHandle FindSessionsHandle;
    FDelegateHandle JoinSessionHandle;

    void HandleCreateSessionComplete(FName SessionName, bool bWasSuccessful);
    void HandleFindSessionsComplete(bool bWasSuccessful);
    void HandleJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
};
