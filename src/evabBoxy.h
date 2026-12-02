#pragma once

#include <evaHandler.h>
#include <evaDelayTimer.h>

#include <evabElementBase.h>
#include <evabScreen.h>
#include <evabKeys.h>

namespace evab
{
    /**
     * @brief Main application controller managing screen, input, and modal overlays
     *
     * Boxy is a singleton that provides global access to the display system,
     * manages the current screen, and handles modal popups.
     */
    class Boxy : public eva::IHandler
    {
    public:
        /**
         * @brief Initializes the Boxy system with a screen and ground element
         *
         * @tparam TScreen Screen type to use
         * @tparam TFont Font type to use
         * @tparam Args Additional arguments for screen constructor
         * @param aGround Base element to display
         * @param args Arguments forwarded to screen constructor
         */
        template <class TScreen, class TFont, typename... Args>
        static void Begin(ElementBase *aGround, Args &&...args)
        {
            static TFont font;
            static TScreen screen(&font, args...);
            begin(&screen, aGround);
        }

        /**
         * @brief Initializes the Boxy system with a screen and ground element
         *
         * @tparam TScreen Screen type to use
         * @tparam Args Additional arguments for screen constructor
         * @param aGround Base element to display
         * @param args Arguments forwarded to screen constructor
         */
        template <class TScreen, typename... Args>
        static void Begin(ElementBase *aGround, Args &&...args)
        {
            static TScreen screen(args...);
            begin(&screen, aGround);
        }

        /**
         * @brief Forwards key events to the ground element
         *
         * @param aKey Key code to process
         */
        static void Key(Keys aKey);

        /**
         * @brief Gets the current screen pointer
         *
         * @return Pointer to current screen, or nullptr if modal is active
         */
        static Screen *GetScreen();

        /**
         * @brief Gets the singleton instance
         *
         * @return Pointer to the Boxy singleton
         */
        static Boxy *Instance();

        /**
         * @brief Displays a temporary modal with a named integer value
         *
         * @param aName Label text
         * @param aValue Integer value to show
         */
        static void Message(const __FlashStringHelper *, const char *aText);

    private:
        /**
         * @brief Common setup logic for all Begin overloads
         *
         * @param aScreen Screen instance to install
         * @param aGround Ground element to display
         */
        static void begin(Screen *aScreen, ElementBase *aGround);

        /**
         * @brief IHandler callback implementation
         *
         * @param void* Unused
         * @param eva::CallbackInfo Callback information
         */
        void invoke(void *, eva::CallbackInfo) override;

    private:
        Screen *mScreen;                        ///< Current screen instance
        ElementBase *mGround;                   ///< Ground element being displayed
        eva::DelayTimer mMessageTimer {this};   ///< Timer for modal visibility
    };
}