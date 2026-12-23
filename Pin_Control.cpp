#include "Pin_Control.h"

// Constructor
Pin_Control::Pin_Control() : pin(0),
             State(false),
             PulseDuty(500),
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

void Pin_Control::Pulse(int16_t Count, bool Blocking)
{
    Pulse(Count, PulseDuty, Blocking);
}

void Pin_Control::Pulse(int16_t Count, uint16_t Duty, bool Blocking)
{
    PulseDuty = Duty;
    AnimationDelay = 0;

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

void Pin_Control::DelayedPulse(uint16_t DurationMs, int16_t Count, uint16_t Duty, bool Blocking)
{
    PulseDuty = Duty;
    AnimationDelay = DurationMs;
    if (Count < 0)
    {
        // Pulse forever
        PulseCount = -1;
    }
    else
    {
        // ON + OFF transitions
        PulseCount = (Count * 2) + 2;
    }

    Animation = true;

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

void Pin_Control::Update()
{
    ProcessAnimation();
}

void Pin_Control::BlockingUpdate()
{
    while (Animation)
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
    
    if ((uint32_t)(millis() - LastAnimation) < (PulseDuty + AnimationDelay))
    {
        return;
    }

    AnimationDelay = 0;
    LastAnimation = millis();

    Toggle();

    // Finite Pulse sequence
    if (PulseCount > 0)
    {
        PulseCount--;

        if (PulseCount == 0)
        {
            Toggle();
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
    
    if ((uint32_t)(millis() - LastAnimation) < (PulseDuty + AnimationDelay))
    {
        return State;
    }

    return !State;
}