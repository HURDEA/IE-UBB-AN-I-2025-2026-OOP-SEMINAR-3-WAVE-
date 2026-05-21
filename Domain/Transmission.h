#pragma once
#include <string>

/**
 * @enum Priority
 * @brief Specifies the urgency level of a radio transmission.
 */
enum class Priority {
    LOW,
    NORMAL,
    IMPORTANT
};

/**
 * @class Transmission
 * @brief Represents a single logged radio transmission entity.
 */
class Transmission {
private:
    int id;
    std::string sender;
    std::string receiver;
    std::string content;
    Priority priority;

public:
    /**
     * @brief Constructs a new Transmission entry.
     * @param id Unique identifier.
     * @param sender Sending station or operator.
     * @param receiver Receiving station or operator.
     * @param content Text payload of the transmission.
     * @param priority Urgency categorization.
     */
    Transmission(int id, const std::string& sender, const std::string& receiver, const std::string& content, Priority priority);

    /** @brief Gets the unique ID. */
    int getId() const;

    /** @brief Gets the sender identifier. */
    std::string getSender() const;

    /** @brief Gets the receiver identifier. */
    std::string getReceiver() const;

    /** @brief Gets the literal text content. */
    std::string getContent() const;

    /** @brief Gets the priority variant. */
    Priority getPriority() const;

    /**
     * @brief Converts string text content into its Morse code text representation.
     * @param content Raw string message to compile.
     * @return String containing mapped dots, dashes, and standard gaps.
     */
    static std::string getMorseCode(const std::string& content);
};