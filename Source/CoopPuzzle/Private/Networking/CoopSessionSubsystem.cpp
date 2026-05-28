#include "Networking/CoopSessionSubsystem.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "OnlineSubsystem.h"

namespace
{
    const FName RelayRoomsSessionName = NAME_GameSession;
}

IOnlineSessionPtr UCoopSessionSubsystem::GetSessionInterface() const
{
    if (const IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get())
    {
        return OnlineSubsystem->GetSessionInterface();
    }

    return nullptr;
}

void UCoopSessionSubsystem::HostSession(int32 PublicConnections)
{
    IOnlineSessionPtr Sessions = GetSessionInterface();
    if (!Sessions.IsValid())
    {
        return;
    }

    FOnlineSessionSettings Settings;
    Settings.bIsLANMatch = true;
    Settings.bShouldAdvertise = true;
    Settings.bUsesPresence = false;
    Settings.NumPublicConnections = FMath::Clamp(PublicConnections, 2, 4);

    CreateSessionHandle = Sessions->AddOnCreateSessionCompleteDelegate_Handle(
        FOnCreateSessionCompleteDelegate::CreateUObject(this, &UCoopSessionSubsystem::HandleCreateSessionComplete));

    Sessions->CreateSession(0, RelayRoomsSessionName, Settings);
}

void UCoopSessionSubsystem::FindAndJoinSession()
{
    IOnlineSessionPtr Sessions = GetSessionInterface();
    if (!Sessions.IsValid())
    {
        return;
    }

    ActiveSearch = MakeShared<FOnlineSessionSearch>();
    ActiveSearch->bIsLanQuery = true;
    ActiveSearch->MaxSearchResults = 20;

    FindSessionsHandle = Sessions->AddOnFindSessionsCompleteDelegate_Handle(
        FOnFindSessionsCompleteDelegate::CreateUObject(this, &UCoopSessionSubsystem::HandleFindSessionsComplete));

    Sessions->FindSessions(0, ActiveSearch.ToSharedRef());
}

void UCoopSessionSubsystem::HandleCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
    IOnlineSessionPtr Sessions = GetSessionInterface();
    if (Sessions.IsValid())
    {
        Sessions->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionHandle);
    }

    if (bWasSuccessful)
    {
        UGameplayStatics::OpenLevel(GetWorld(), TEXT("/Game/Maps/L_PuzzleWing"), true, TEXT("listen"));
    }
}

void UCoopSessionSubsystem::HandleFindSessionsComplete(bool bWasSuccessful)
{
    IOnlineSessionPtr Sessions = GetSessionInterface();
    if (!Sessions.IsValid())
    {
        return;
    }

    Sessions->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsHandle);

    if (bWasSuccessful && ActiveSearch.IsValid() && ActiveSearch->SearchResults.Num() > 0)
    {
        JoinSessionHandle = Sessions->AddOnJoinSessionCompleteDelegate_Handle(
            FOnJoinSessionCompleteDelegate::CreateUObject(this, &UCoopSessionSubsystem::HandleJoinSessionComplete));

        Sessions->JoinSession(0, RelayRoomsSessionName, ActiveSearch->SearchResults[0]);
    }
}

void UCoopSessionSubsystem::HandleJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
    IOnlineSessionPtr Sessions = GetSessionInterface();
    if (!Sessions.IsValid())
    {
        return;
    }

    Sessions->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionHandle);

    FString TravelUrl;
    if (Result == EOnJoinSessionCompleteResult::Success && Sessions->GetResolvedConnectString(SessionName, TravelUrl))
    {
        if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0))
        {
            PlayerController->ClientTravel(TravelUrl, TRAVEL_Absolute);
        }
    }
}
