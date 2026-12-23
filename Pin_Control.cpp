#include "Pin_Control.h"

// Constructor
Pin_Control::Pin_Control() : pin(0),
                             State(false),
                             PulseCycle(500),
                             PulseCount(0),
                             Animation(false),
                             LastAnimation(0),
                             LastUpdate(0),
                             AnimationDelay(0)
{
}

void Pin_Control::Setup(byte AssignedPin)
{
    pin = AssignedPin;

    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
    State = false;

    Animation = false;
    AnimationDelay = 0;
    PulseCount = 0;
}

void Pin_Control::Toggle()
{
    State = !State;

    digitalWrite(pin, State);

    LastUpdate = millis();
}

void Pin_Control::TurnOn()
{
    digitalWrite(pin, HIGH);
    State = true;
    Animation = false;
    PulseCount = 0;
    AnimationDelay = 0;
    LastUpdate = millis();
}

void Pin_Control::TurnOff()
{
    digitalWrite(pin, LOW);
    State = false;
    Animation = false;
    PulseCount = 0;
    AnimationDelay = 0;
    LastUpdate = millis();
}

void Pin_Control::DelayedToggle(uint16_t DurationMs)
{
    Animation = true;
    PulseCount = 2;
    AnimationDelay = DurationMs;
    LastAnimation = millis();
}

void Pin_Control::Pulse(int32_t Count, bool Blocking)
{
    Pulse(Count, PulseCycle, Blocking);
}

void Pin_Control::Pulse(int32_t Count, uint16_t Duty, bool Blocking)
{
    PulseCycle = Duty;
    AnimationDelay = 0;

    if (Count == 0)
    {
        return;
    }

    if (Count < 0)
    {
        // Pulse forever
        PulseCount = -1;
    }
    else
    {
        // ON + OFF transitions
        PulseCount = Count * 2;
    }

    Animation = true;

    Toggle();

    if (PulseCount > 0)
    {
        PulseCount--;
    }

    LastAnimation = millis();

    if (Blocking)
    {
        BlockingUpdate();
    }
}

void Pin_Control::DelayedPulse(uint16_t DurationMs, int32_t Count, uint16_t Duty, bool Blocking)
{
    // No delay required, use normal Pulse
    if (DurationMs == 0)
    {
        Pulse(Count, Duty, Blocking);
        return;
    }

    PulseCycle = Duty;
    AnimationDelay = DurationMs;

    if (Count == 0)
    {
        return;
    }

    if (Count < 0)
    {
        // Pulse forever
        PulseCount = -1;
    }
    else
    {
        // ON + OFF transitions
        PulseCount = Count * 2;
    }

    Animation = true;

    // Do not toggle or decrement PulseCount yet
    LastAnimation = millis();

    if (Blocking)
    {
        BlockingUpdate();
    }
}

void Pin_Control::Update()
{
    ProcessAnimation();
}

void Pin_Control::BlockingUpdate(uint16_t DurationMs)
{
    uint32_t StartTime = millis();

    while (Animation && ((uint32_t)(millis() - StartTime) < DurationMs))
    {
        ProcessAnimation();
        delay(1);
    }
}

void Pin_Control::BlockingUpdate(uint16_t DurationMs)
{
    unsigned long Timer = millis() + DurationMs;
    while ((Animation) && (millis() < Timer))
    {
        ProcessAnimation();
        delay(1);
    }
}

void Pin_Control::ProcessAnimation()
{
    if (!Animation)
    {
        return;
    }

    // Default to the normal pulse interval
    uint16_t Interval = PulseCycle;

    // Override with the initial delay if configured
    if (AnimationDelay > 0)
    {
        Interval = AnimationDelay;
    }

    if ((uint32_t)(millis() - LastAnimation) < Interval)
    {
        return;
    }

    // Initial delay has now been consumed
    AnimationDelay = 0;
    LastAnimation += Interval;

    Toggle();

    // Finite pulse sequence
    if (PulseCount > 0)
    {
        PulseCount--;

        if (PulseCount == 0)
        {
            Animation = false;
        }
    }
}

bool Pin_Control::NextState()
{
    if (!Animation)
    {
        return State;
    }

    uint16_t Interval = PulseCycle;

    if (AnimationDelay > 0)
    {
        Interval = AnimationDelay;
    }

    if ((uint32_t)(millis() - LastAnimation) < Interval)
    {
        return State;
    }

    return !State;
}