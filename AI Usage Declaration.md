# AI Usage Declaration

## Tools and Sessions

### Session 1 — Initial SFML UI Learning & Setup
- **AI tool:** GitHub Copilot in Visual Studio Code (Copilot SDK).
- **Model:** Not exposed in the assistant interface (unidentifiable).
- **Date & time:** October 27, 2026, approximately 8:01 PM–11:04 PM (UTC+07:00).
- **Related commit:** `50c59bc` (*Add SFML game board UI*).

### Session 2 — Merge Conflict Resolution & Project Progress Audit
- **AI tool:** Google Antigravity.
- **Model:** Gemini 4 Neon (High).
- **Date & time:** November 29, 2026, approximately 1:34 PM–2:40 PM (UTC+07:00).
- **Related commit:** `be7b3de` (*Merge branch 'main'*).

### Session 3 — Build Fixing, Guided UI/UX Development & Asset Completion
- **AI tool:** Google Antigravity (including its built-in image generation subagent for two stone textures).
- **Model:** Gemini 4 Neon (High).
- **Date & time:** December 2, 2026, approximately 3:27 PM–7:35 PM (UTC+07:00).
- **Related commits:** `4216c02`, `d7eddab`, `6c36889`, `a629996`, `6e84558`, `2b921d3`.

---

## Purpose and Scope of AI Assistance

AI was used primarily as a **tutor, code reviewer, debugging partner, and learning guide** rather than a black-box code generator. Across the three sessions, assistance covered:

1. **Understanding the existing codebase & SFML 3.1 (Session 1):**
   - Explaining repository architecture (`controller/`, `engine/`, `ui/`, `debug/`), board coordinates, SFML window creation, event polling, stone rendering, and CMake/SFML configuration.
   - Providing an initial SFML window scaffold and ordered implementation guidance that the student studied and adapted into the board UI.
2. **Merge troubleshooting & structured project planning (Session 2 & early Session 3):**
   - Explaining and resolving Git merge conflicts across `CMakeLists.txt`, `ui/game_window.hpp`, and `ui/game_window.cpp` (re-enabling `SFML_BUILD_AUDIO` and reconciling the redesigned handler-based UI with earlier local changes).
   - Auditing overall project progress across engine, AI, UI/audio, build tooling, and documentation, and creating a beginner-friendly, step-by-step UI-first development roadmap.
   - Explaining practical developer workflows, including navigating large C++ source files in VS Code (`Ctrl+G`, `Ctrl+Shift+O`, Git diff), coordinating edits safely between editors, and maintaining clean atomic commits.
3. **Guided debugging, UI/UX refinements & asset support (Session 3):**
   - Diagnosing a C++20 MinGW compilation error (`u8"..."` `char8_t` conversion in `ui/game_window.hpp`) and fixing `const char*` / `va_arg` issues in `debug/log.hpp` and `debug/log.cpp`.
   - Explaining the root causes behind specific UI and audio bugs so the student could implement fixes independently.
   - Brightening the existing white stone textures (`assets/textures/stone_white_0.png`, `stone_white_1.png`), generating the missing `"Post apocalyptic"` stone textures (`stone_black_2.png`, `stone_white_2.png`), and assisting with targeted polish in `ui/game_window.cpp`, `ui/game_window.hpp`, and `ui/assets.cpp`.

---

## Student Learning, Knowledge Absorption, and Ownership

A defining focus of the student's AI usage was **active learning and comprehension**—consistently asking *"why"* before applying changes and translating explanations into hands-on implementation and verification:

- **Proactive conceptual questioning:** Whenever the roadmap suggested a fix, the student explicitly requested deeper technical explanations before coding—such as:
  - *Control flow & SFML texture filtering:* Understanding why placing `setSmooth(true)` inside `if (!loadFromFile(...))` meant smoothing only ran on load failure, and why omitting `notification` in `audio::SFX::setVolume()` left toast alerts stuck at 100% volume.
  - *Color channels & 2D layout math:* Understanding RGBA alpha transparency (`50` vs. `255`) and SFML top-down Y-axis coordinate calculations (`size.y - indicator.size.y - menuMargin` vs. `buttonHeight`) for `TurnIndicator`.
  - *Data-driven asset loading:* Understanding how `DropdownSelector` indices map directly to `stone_black_<index>.png` / `stone_white_<index>.png` and why mismatched indices silently fail while displaying stale labels.
- **Independent implementation & clean Git discipline:** After studying each explanation, the student personally edited, rebuilt, tested, and committed incremental UI/UX improvements in VS Code—including automatic `./saves` creation and enabling `sf::Style::Close` (`4216c02`), hiding the Settings popup on startup and correcting its title (`d7eddab`), removing per-frame console log spam (`6c36889`), and fixing texture smoothing and notification volume (`a629996`).
- **Critical runtime verification & debugging instinct:** Rather than blindly trusting suggestions, the student tested every build live. After fixing `TurnIndicator` alpha and alignment, the student observed that placed white stones still appeared dull gray, correctly ruled out a stale executable by verifying earlier updates were live, and drove further pixel-level investigation that revealed the source PNG itself had a gray body (`RGB 195`) rather than an alpha bug.
- **Progressive growth in engineering practices:** Across sessions, the student progressed from needing help navigating a single SFML window to independently locating code across a 1,200+ line UI file, managing multi-commit Git merges, verifying builds against runtime behavior, and decomposing UI improvements into focused, well-scoped commits.

---

## Authorship Transparency & Limitations

- Because AI provided conceptual explanations, debugging assistance, specific code fixes (merge resolution, `debug/log.*`, C++20 `u8` fix, `DropdownSelector::switchSelection` bounds/result validation, atomic `texture::Stone::loadTexture`), and image asset processing/generation (`stone_white_{0,1}.png` brightening and `stone_{black,white}_2.png` creation), the resulting work is **collaboratively AI-assisted** rather than either purely AI-generated or purely unaided.
- Every change integrated into the repository was reviewed, built, and verified in context by the student, who takes full responsibility for understanding, testing, and presenting the submitted codebase.
- AI guidance was scoped to the source files, build diagnostics, and runtime observations available during the documented sessions and does not independently certify uninspected parts of the project.
