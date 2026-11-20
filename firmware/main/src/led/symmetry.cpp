#include "symmetry.h"
#include "led.h"
#include "effect.h"

#include <FastFX.h>
#include <FFXCoreEffects.h>

#include <string>

/**
 * @brief Update the symmetry pattern based on the current value
 *
 */
void update_symmetry()
{
    switch (currentSymmetry)
    {
    case VERTEX:
        symmetry_vertex();
        break;
    case MIRROR:
        symmetry_mirror();
        break;
    case CYCLIC:
        symmetry_cyclic();
        break;
    case NONE: // fallthrough
    default:
        symmetry_none();
        break;
    }
}

/**
 * @brief Symmetry pattern for no symmetry (linear strip)
 *
 */
void symmetry_none()
{
    for (int segment = 0; segment < NUM_SEGMENTS; segment++)
    {
        FFXSegment *seg = segments[segment].segment;
        seg->setFX(getEffect(seg->getLength()));
    }
}

/**
 * @brief Symmetry pattern for vertex (out/in alternating)
 *
 */
void symmetry_vertex()
{
    for (int vertex = 0; vertex < CUBE_VERTICES; vertex++)
    {
        for (int segment = vertex * SEGMENT_PER_VERTEX; segment < ((vertex * SEGMENT_PER_VERTEX) + SEGMENT_PER_VERTEX); segment++)
        {
            FFXSegment *seg = segments[segment].segment;
            seg->setFX(getEffect(seg->getLength()));

            // Alternate direction of even/odd vertices
            // Reverse the fx direction of strips with flipped directions from vertex
            if ((vertex % 2 == 0 && segments[segment].direction == IN) || (vertex % 2 != 0 && segments[segment].direction == OUT))
            {
                seg->getFX()->setMovement(getInverseDirection(currentDirection));
            }
        }
    }
}

/**
 * @brief Symmetry pattern for mirror (same plane goes same direction)
 *
 */
void symmetry_mirror()
{
    String segment1Z = "1Z";
    String segment2Z = "2Z";
    String segment4Z = "4Z";
    String segment5Z = "5Z";
    String segment2X = "2X";
    String segment3X = "3X";
    String segment5X = "5X";
    String segment6X = "6X";

    for (int segment = 0; segment < NUM_SEGMENTS; segment++)
    {
        FFXSegment *seg = segments[segment].segment;
        seg->setFX(getEffect(seg->getLength()));
    }

    FFXSegment *toInvert[] = {
        fxctrlr.findSegment(segment1Z),
        fxctrlr.findSegment(segment2Z),

        fxctrlr.findSegment(segment4Z),
        fxctrlr.findSegment(segment5Z),

        fxctrlr.findSegment(segment2X),
        fxctrlr.findSegment(segment3X),

        fxctrlr.findSegment(segment5X),
        fxctrlr.findSegment(segment6X)};

    for (int i = 0; i < sizeof(toInvert) / sizeof(toInvert[0]); i++)
    {
        toInvert[i]->getFX()->setMovement(getInverseDirection(currentDirection));
    }
}

/**
 * @brief Symmetry pattern for cyclic (circles but sides do a diamond thing)
 *
 */
void symmetry_cyclic()
{
    String segment4X = "4X";
    String segment7X = "7X";
    String segment2X = "2X";
    String segment3X = "3X";

    for (int segment = 0; segment < NUM_SEGMENTS; segment++)
    {
        FFXSegment *seg = segments[segment].segment;
        seg->setFX(getEffect(seg->getLength()));
    }

    FFXSegment *toInvert[] = {
        fxctrlr.findSegment(segment4X),
        fxctrlr.findSegment(segment7X),

        fxctrlr.findSegment(segment2X),
        fxctrlr.findSegment(segment3X),
    };

    for (int i = 0; i < sizeof(toInvert) / sizeof(toInvert[0]); i++)
    {
        toInvert[i]->getFX()->setMovement(getInverseDirection(currentDirection));
    }
}

/**
 * @brief Get the string name of a symmetry
 *
 * @param symmetry symmetry to retrieve name of
 * @return std::string string name of the symmetry
 */
std::string symmetryName(SYMMETRY_T symmetry)
{
    switch (symmetry)
    {
    case NONE:
        return "none";
    case VERTEX:
        return "vertex";
    case MIRROR:
        return "mirror";
    case CYCLIC:
        return "cyclic";
    default:
        return "unknown";
    }
}