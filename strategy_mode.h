// strategy_mode.hpp
#pragma once

#include <string>
#include <vector>
#include <map>
#include <set>
#include <memory>
#include <cstdint>

namespace StrategyMode
{

    // Basic enums / aliases
    using UUID = std::string;
    using PlayerId = std::string;

    enum class DifficultyLevel
    {
        EASY,
        MEDIUM,
        HARD
    };
    enum class PlayType
    {
        RUN,
        PASS,
        PLAY_ACTION
    };
    enum class Role
    {
        QB,
        RB,
        WR,
        TE,
        LB,
        CB,
        S,
        DL
    };
    enum class Skill
    {
        ROUTE_RUNNING,
        CATCHING,
        AWARENESS,
        SPEED
    };

    // Forward declarations
    class Scenario;
    class DefensiveFormation;
    class PlayOption;
    class Playbook;
    class PlayEvaluator;
    class Outcome;
    class PlayerProfile;
    class XPSystem;
    class AnimationController;
    class UIManager;
    class AccessibilitySettings;

    // --- Outcome (value) ---
    class Outcome
    {
    public:
        Outcome();
        // Data members (public for simple value object)
        int yardsGained;
        bool turnover;
        std::string description;
        bool success;
    };

    // --- PlayOption (domain) ---
    class PlayOption
    {
    public:
        PlayOption() = default;
        PlayOption(const std::string &id, const std::string &name, PlayType type);

        // Attributes
        std::string playId;
        std::string name;
        PlayType type;
        float riskScore;
        float successRateBaseline;

        // Methods (declarations only)
        Outcome simulateOutcome(const Scenario &scenario) const;
        float isCompatibleWith(const DefensiveFormation &formation) const;
    };

    // --- DefensiveFormation (domain) ---
    class DefensiveFormation
    {
    public:
        DefensiveFormation() = default;
        DefensiveFormation(const std::string &id, const std::string &name);

        std::string formationId;
        std::string name;
        std::map<Role, int> playersByRole;
        std::set<std::string> tags;

        bool matchesPattern(/* const GameState& state */) const;
        std::string getThreatProfile() const;
    };

    // --- Scenario (value object) ---
    class Scenario
    {
    public:
        Scenario() = default;
        Scenario(const UUID &id);

        UUID scenarioId;
        std::shared_ptr<DefensiveFormation> formation;
        std::string fieldPosition;
        int timeRemaining;
        std::vector<std::shared_ptr<PlayOption>> recommendedPlays;
        std::vector<std::shared_ptr<PlayOption>> choices;

        Outcome evaluateChoice(const PlayOption &choice) const;
        std::vector<std::string> getHints() const;
    };

    // --- Playbook (repository) ---
    class Playbook
    {
    public:
        Playbook() = default;

        // Map playId -> PlayOption
        std::map<std::string, std::shared_ptr<PlayOption>> plays;

        std::vector<std::shared_ptr<PlayOption>> getPlays(const std::string &filter = "") const;
        std::shared_ptr<PlayOption> getPlayById(const std::string &id) const;
    };

    // --- PlayEvaluator (service) ---
    class PlayEvaluator
    {
    public:
        PlayEvaluator() = default;

        // Evaluate play for scenario, produce an EvaluationResult (here Outcome/score)
        Outcome evaluate(const PlayOption &play, const Scenario &scenario) const;
        int scoreChoice(const PlayOption &play, const Scenario &scenario) const;
    };

    // --- PlayerProfile (model) ---
    class PlayerProfile
    {
    public:
        PlayerProfile() = default;
        PlayerProfile(const PlayerId &id);

        PlayerId playerId;
        std::map<Skill, int> skillLevels;
        int xp;
        // settings placeholder
        bool colorBlindPreference;

        void awardXP(int amount);
        void adjustSkill(Skill skill, int delta);

        // optional getters/setters
        int getXP() const;
    };

    // --- XPSystem (service) ---
    class XPSystem
    {
    public:
        XPSystem() = default;

        // configuration data (placeholder)
        struct XPConfig
        {
            int baseXP = 10;
        };

        XPConfig rules;

        int computeXP(const class TrainingSession &session) const;
        void award(const class TrainingSession &session, PlayerProfile &player) const;
    };

    // --- AnimationController (adapter) ---
    class AnimationController
    {
    public:
        AnimationController() = default;

        // play animations; adapters to engine/animator
        void playScenarioAnimation(const Scenario &scenario, const Outcome &outcome) const;
        void playFeedbackAnimation(bool correct) const;
    };

    // --- AccessibilitySettings (value/config) ---
    class AccessibilitySettings
    {
    public:
        AccessibilitySettings() = default;

        bool colorBlindMode = false;
        bool highContrast = false;
        bool subtitleEnabled = false;

        void apply(/* StrategyModeView& view */) const;
    };

    // --- UIManager (presentation) ---
    class UIManager
    {
    public:
        UIManager() = default;

        // reference to view and settings (abstracted)
        std::shared_ptr<AccessibilitySettings> accessibilityMode;

        void renderScenario(const Scenario &scenario) const;
        void showResult(const Outcome &outcome) const;
        void showScore(int score) const;
    };

    // --- TrainingSession (controller) ---
    class TrainingSession
    {
    public:
        TrainingSession() = default;
        TrainingSession(const UUID &id, std::shared_ptr<PlayerProfile> player);

        UUID sessionId;
        std::vector<std::shared_ptr<Scenario>> scenarios;
        size_t currentIndex = 0;
        DifficultyLevel difficulty = DifficultyLevel::MEDIUM;
        std::shared_ptr<PlayerProfile> player;
        int score = 0;

        // External subsystems (injected or created)
        std::shared_ptr<Playbook> playbook;
        std::shared_ptr<PlayEvaluator> evaluator;
        std::shared_ptr<XPSystem> xpSystem;
        std::shared_ptr<AnimationController> animation;
        std::shared_ptr<UIManager> uiManager;

        // Behavior
        void start();
        void nextScenario();
        Outcome submitChoice(const std::string &playId);
        void end();
        int calculateScore() const;

        // helpers
        std::shared_ptr<Scenario> currentScenario() const;
    };

} // namespace StrategyMode
