# Unreal Co-op Puzzle Portfolio Project

> 🚧 Status: In Development — May 2026  

> Built with Unreal Engine 5.5 | C++ | Listen Server + Dedicated Server compatible


**Working title:** Relay Rooms

Relay Rooms is a small 2 to 4 player Unreal Engine co-op puzzle game designed to show practical multiplayer gameplay engineering: replicated puzzle state, authority-owned interactables, networked object handoff, and a clean lobby/session flow.

The target is not a huge content project. The target is a polished vertical slice with 3 to 5 puzzle rooms that makes your networking judgment obvious in a portfolio video.


## Technical Highlights
- Server-authoritative puzzle state via replicated UObjects
- Custom net serialization for puzzle room state
- Session management using Epic Online Services / Steam OSS
- Dedicated server compatible architecture


## Portfolio Differentiator

Most multiplayer portfolio projects lean on combat. This one focuses on synchronized world state:

- Pressure plates that replicate occupancy and trigger shared mechanisms.
- Doors and moving platforms driven by server-authoritative puzzle state.
- Pickups with networked ownership, carry/drop/hand-off interactions, and physics reactivation.
- Room managers that combine several replicated actors into readable puzzle rules.
- Lobby and session code that supports 2 to 4 players entering a match together.

## Project Scope

- 1 main menu / lobby map.
- 1 gameplay map containing 3 to 5 compact rooms.
- 2 to 4 players.
- 3 reusable puzzle elements: pressure plate, relay cube, moving platform or timed door.
- 1 object handoff mechanic.
- 1 replicated objective state HUD.
- 1 short final room that combines all earlier mechanics.

## Folder Guide

- `Source/CoopPuzzle/` contains Unreal C++ starter classes.
- `docs/` contains the game design, networking architecture, milestones, and portfolio case study outline.
- `Config/DefaultEngine.ini` contains basic local listen-server map defaults.


## First Build Goal

Build a two-client vertical slice:

1. Host creates a listen session from the lobby.
2. Client joins and travels into the gameplay map.
3. Both players can stand on pressure plates and see doors/platforms react.
4. One player picks up a cube, drops it onto a plate, and hands it to another player.
5. Puzzle state is visible and synchronized on both clients.

Record that slice with two PIE windows or a packaged listen server plus client.


## Demo
> Video coming soon — targeting first playable in June 2026

## What I'm Not Using
Deliberately avoiding Blueprint-only solutions — 
all gameplay systems written in C++ with Blueprint exposure where appropriate.
