#include "Autonomy.h"

Autonomy::Autonomy()
{
}

void Autonomy::Init()
{
}

void Autonomy::Loop()
{
    switch (state)
    {
    case START:
        start();
        break;

    case SEARCH:
        search();
        break;

    case LINE_AVOID:
        lineAvoid();
        break;

    case ATTACK:
        attack();
        break;

    case DEFEND:
        defend();
        break;

    default:
        break;
    }
}

void Autonomy::start()
{
    // Start of state logic (run on change)
    if (lastState != state)
    {
        // Left for consistency probably wont need this
        switch (lastState)
        {
        case SEARCH:
            break;
        case LINE_AVOID:
            break;
        case ATTACK:
            break;
        case DEFEND:
            break;
        default:
            break;
        }
    }

    // State logic (always run)
    
    // TODO MTK: What needs to be done at start?
    // For now I just move directly to search after a delay
    static int startMilis = millis();
    int elapsedMilis = millis() - startMilis;

    // Change state logic
    if (elapsedMilis > START_DELAY_MS)
    {
        state = SEARCH;
    }
}

void Autonomy::search()
{   
    // Start of state logic (run on change)
    if (lastState != state)
    {
        switch (lastState)
        {
        case START:
            break;
        case LINE_AVOID:
            break;
        case ATTACK:
            break;
        case DEFEND:
            break;
        default:
            break;
        }
    }

    
    // State logic (always run)

    // Change state logic
    if (false)
    {
        state = ATTACK;
    }
    else if (false)
    {
        state = LINE_AVOID;
    }
}

void Autonomy::lineAvoid()
{
    // Start of state logic (run on change)
    if (lastState != state)
    {
        switch (lastState)
        {
        case START:
            break;
        case SEARCH:
            break;
        case ATTACK:
            break;
        case DEFEND:
            break;
        default:
            break;
        }
    }

    // State logic (always run)

    // Change state logic
    if (false)
    {
        state = ATTACK;
    }
    else if (false)
    {
        state = LINE_AVOID;
    }
}

void Autonomy::attack()
{
    // Start of state logic (run on change)
    if (lastState != state)
    {
        switch (lastState)
        {
        case START:
            break;
        case SEARCH:
            break;
        case LINE_AVOID:
            break;
        case DEFEND:
            break;
        default:
            break;
        }
    }

    // State logic (always run)

    // Change state logic
    if (false)
    {
        state = DEFEND;
    }
}

void Autonomy::defend()
{
    // Start of state logic (run on change)
    if (lastState != state)
    {
        switch (lastState)
        {
        case START:
            break;
        case SEARCH:
            break;
        case LINE_AVOID:
            break;
        case ATTACK:
            break;
        default:
            break;
        }
    }

    // State logic (always run)

    // Change state logic
    if (false)
    {
        state = SEARCH;
    }
}
