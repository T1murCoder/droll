#include "app/adapters/ui/ConsoleView.h"

#include <iostream>
#include <thread>
#include <chrono>

namespace Ansi {
    const char* RESET   = "\033[0m";
    const char* RED     = "\033[31m";
    const char* GREEN   = "\033[32m";
    const char* YELLOW  = "\033[33m";
    const char* BLUE    = "\033[34m";
    const char* MAGENTA = "\033[35m";
    const char* CYAN    = "\033[36m";
    const char* GRAY    = "\033[90m";
    const char* BOLD    = "\033[1m";
}

void ConsoleView::visit(const RollViewModel& model) {
    const auto& res = model.result;

    // Animation (if requested)
    if (model.animate) {
        play_roll_animation(400); // 400 ms of animation
    }

    // Verbose output
    // Format: [ 5, 12 ] + 3
    std::cout << Ansi::GRAY << "[ ";

    // Output the main dice
    for (size_t i = 0; i < res.rolls.size(); ++i) {
        std::cout << res.rolls[i];
        if (i < res.rolls.size() - 1) std::cout << ", ";
    }

    // Output dropped rolls (if any, e.g., when using Advantage)
    if (!res.dropped.empty()) {
        std::cout << " | dropped: ";
        for (size_t i = 0; i < res.dropped.size(); ++i) {
            std::cout << res.dropped[i];
            if (i < res.dropped.size() - 1) std::cout << ", ";
        }
    }

    std::cout << " ]";

    // Print modifiers
    if (res.original_request.modifier != 0) {
        int mod = res.original_request.modifier;
        std::cout << (mod > 0 ? " + " : " - ") << std::abs(mod);
    }

    std::cout << " = " << Ansi::RESET;

    // Final result with critical hits highlighted
    if (res.type == ResultType::CRIT_SUCCESS) {
        std::cout << Ansi::GREEN << Ansi::BOLD << res.total
                  << " (CRITICAL!)" << Ansi::RESET;
    }
    else if (res.type == ResultType::CRIT_FAILURE) {
        std::cout << Ansi::RED << Ansi::BOLD << res.total
                  << " (FAIL!)" << Ansi::RESET;
    }
    else {
        // Regular result - simply bold text
        std::cout << Ansi::BOLD << res.total << Ansi::RESET;
    }

    std::cout << std::endl;
}

void ConsoleView::visit(const HelpViewModel& model) {
    // Header
    std::cout << std::endl;
    std::cout << Ansi::MAGENTA << Ansi::BOLD << model.title << Ansi::RESET << std::endl;
    std::cout << model.description << std::endl << std::endl;

    // Command table
    std::cout << Ansi::BOLD << "Available Commands:" << Ansi::RESET << std::endl;

    for (const auto& cmd : model.commands_usage) {
        // Formatting: command (green) ...indent... Description
        std::cout << "  " << Ansi::GREEN << std::left << std::setw(25) << cmd.first << Ansi::RESET
                  << cmd.second << std::endl;
    }
    std::cout << std::endl;
}

void ConsoleView::visit(const ErrorViewModel& model) {
    if (model.is_critical) {
        std::cerr << Ansi::RED << Ansi::BOLD << "ERROR: "
                  << model.message << Ansi::RESET << std::endl;
    } else {
        std::cerr << Ansi::YELLOW << "Warning: "
                  << model.message << Ansi::RESET << std::endl;
    }
}

void ConsoleView::play_roll_animation(int duration_ms) const {
    auto start_time = std::chrono::steady_clock::now();

    while (true) {
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - start_time).count();

        if (elapsed >= duration_ms) break;

        // Generate a random number for visual noise (without using an RNG engine)
        int fake_roll = (std::rand() % 20) + 1;

        std::cout << "\rRolling... " << fake_roll << std::flush;

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    // Clear the line: carriage return + spaces + carriage return
    std::cout << "\r" << std::string(30, ' ') << "\r";
}