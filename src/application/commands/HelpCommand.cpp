#include "app/application/commands/HelpCommand.h"
#include "app/application/viewmodels/ConcreteViewModels.h"

HelpCommand::HelpCommand(IResultVisitor& v) : view(v) {}

void HelpCommand::execute() {
    HelpViewModel model;
    
    model.title = "D&D CLI Dice Roller";
    model.description = "A simple command-line tool for rolling dice in Dungeons & Dragons 5e.";

    model.commands_usage = {
        { "roll <formula>", "Roll dice using notation (e.g., 2d6, 1d20+5)." },
        { "<formula>", "Implicit roll command (e.g., 'droll 2d6')." },
        { "-adv, --advantage", "Roll with Advantage (roll 2d20, take highest)." },
        { "-dis, --disadvantage", "Roll with Disadvantage (roll 2d20, take lowest)." },
        { "--no-anim", "Disable rolling animation." },
        { "help", "Show this help message." }
    };

    model.accept(view);
}