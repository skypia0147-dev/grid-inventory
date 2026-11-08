#pragma once

// Is the player transformed (werewolf, vampire lord, a modded beast form)?
//
// ★★NOT "the race is unplayable". The vanilla VAMPIRE races are unplayable
// too -- all thirteen in Skyrim.esm/Dawnguard.esm, NordRaceVampire through
// BretonRaceChildVampire, have Playable clear (measured). Asking the playable
// flag treats every vampire player as a beast for good: the quick wheel stood
// down forever (fixed in Wheeler first), and the costume never dressed a
// vampire at all (1.6.6, reported as "the costume checkbox does nothing").
//
// MenuControls carries the engine's own beast-form flag, set by the
// transformation itself, and that is the question being asked. A modded form
// that swaps the race without going through it is caught by the FACE: a
// vampire keeps the player's -- FaceGenHead is set on every vanilla vampire
// race -- while WerewolfBeastRace and DLC1VampireBeastRace have it clear.
// Unplayable AND faceless is a transformation; unplayable with your own face
// is just you, changed.
namespace FUI::BeastForm
{
    [[nodiscard]] inline bool PlayerTransformed()
    {
        if (auto* mc = RE::MenuControls::GetSingleton(); mc && mc->InBeastForm()) {
            return true;
        }
        auto* p = RE::PlayerCharacter::GetSingleton();
        auto* race = p ? p->GetRace() : nullptr;
        if (!race || race->GetPlayable()) return false;
        return !race->data.flags.any(RE::RACE_DATA::Flag::kFaceGenHead);
    }
}
