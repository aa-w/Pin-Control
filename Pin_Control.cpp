#include "Pin_Control.h"

// Constructor
Pin_Control::Pin_Control() : pin(0),
             State(false),
             BlinkDuty(500),
             BlinkCount(0),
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
    BlinkCount = 0;
}

void Pin_Control::Toggle()
{
    State = !State;

    digitalWrite(pin, State);

    LastUpdate = micros();
}

void Pin_Control::TurnOn()
{
    digitalWrite(pin, HIGH);
    State = true;
    Animation = false;
    BlinkCount = 0;
    AnimationDelay = 0;
    LastUpdate = micros();
}

void Pin_Control::TurnOff()
{
    digitalWrite(pin, LOW);
    State = false;
    Animation = false;
    BlinkCount = 0;
    AnimationDelay = 0;
    LastUpdate = micros();
}

void Pin_Control::DelayedToggle(uint16_t DurationMs)
{
    Animation = true;
    BlinkCount = 2;
    AnimationDelay = (DurationMs * 1000);
    LastAnimation = micros();
}

void Pin_Control::Blink(int16_t Count, bool Blocking)
{
    Blink(Count, BlinkDuty, Blocking);
}

void Pin_Control::Blink(int16_t Count, uint16_t Duty, bool Blocking)
{
    BlinkDuty = Duty;
    AnimationDelay = 0;

    if (Count < 0)
    {
        // Blink forever
        BlinkCount = -1;
    }
    else
    {
        // ON + OFF transitions
        BlinkCount = Count * 2;
    }

    Animation = true;

    Toggle();

    if (BlinkCount > 0)
    {
        BlinkCount--;
    }

    LastAnimation = micros();

    if (Blocking)
    {
        BlockingUpdate();
    }
}

void Pin_Control::DelayedBlink(uint16_t DurationMs, int16_t Count, uint16_t Duty, bool Blocking)
{
    BlinkDuty = Duty;
    AnimationDelay = (DurationMs * 1000);
    if (Count < 0)
    {
        // Blink forever
        BlinkCount = -1;
    }
    else
    {
        // ON + OFF transitions
        BlinkCount = (Count * 2) + 2;
    }

    Animation = true;

    if (BlinkCount > 0)
    {
        BlinkCount--;
    }

    LastAnimation = micros();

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
    unsigned long Timer = micros() + (DurationMs * 1000);
    while ((Animation) && (micros() < Timer))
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
    
    if ((uint32_t)(micros() - LastAnimation) < (BlinkDuty + AnimationDelay))
    {
        return;
    }

    AnimationDelay = 0;
    LastAnimation = micros();

    Toggle();

    // Finite blink sequence
    if (BlinkCount > 0)
    {
        BlinkCount--;

        if (BlinkCount == 0)
        {
            Toggle();
            Animation = false;
        }
    }
}