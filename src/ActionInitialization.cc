#include "ActionInitialization.hh"

#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"

void ActionInitialization::Build() const
{
    // 1️⃣ PRIMARY GENERATOR (MANDATORY)
    SetUserAction(new PrimaryGeneratorAction());

    // 2️⃣ EVENT ACTION
    auto eventAction = new EventAction();
    SetUserAction(eventAction);

    // 3️⃣ STEPPING ACTION
    SetUserAction(new SteppingAction(eventAction));

    // 4️⃣ RUN ACTION
    SetUserAction(new RunAction());
}
