#include "Quantizer.h"
#include <algorithm>

const std::vector<std::vector<int>>& Quantizer::getScaleIntervals()
{
    static const std::vector<std::vector<int>> intervals = {
        {0,1,2,3,4,5,6,7,8,9,10,11}, // Chromatic
        {0,2,4,5,7,9,11},             // Major
        {0,2,3,5,7,8,10},             // Natural Minor
        {0,2,4,7,9},                  // Major Pentatonic
        {0,3,5,7,10},                 // Minor Pentatonic
        {0,3,5,6,7,10},               // Blues
        {0,2,3,5,7,9,10},             // Dorian
        {0,2,4,5,7,9,10},             // Mixolydian
        {0,1,3,5,7,8,10},             // Phrygian
        {0,2,4,6,7,9,11},             // Lydian
        {0,2,4,6,8,10},               // Whole Tone
        {0,2,3,5,7,8,11},             // Harmonic Minor
    };
    return intervals;
}

juce::StringArray Quantizer::getScaleNames()
{
    return {
        "Chromatic", "Major", "Natural Minor", "Major Pentatonic",
        "Minor Pentatonic", "Blues", "Dorian", "Mixolydian",
        "Phrygian", "Lydian", "Whole Tone", "Harmonic Minor"
    };
}

void Quantizer::setRootNote(int root)
{
    root = juce::jlimit(0, 11, root);
    if (rootNote != root) { rootNote = root; rebuildNoteTable(); }
}

void Quantizer::setScale(Scale s)
{
    if (scale != s) { scale = s; rebuildNoteTable(); }
}

void Quantizer::setOctaveRange(int minOct, int maxOct)
{
    minOct = juce::jlimit(0, 8, minOct);
    maxOct = juce::jlimit(0, 8, maxOct);
    if (minOct > maxOct) std::swap(minOct, maxOct);
    if (octaveMin != minOct || octaveMax != maxOct)
    {
        octaveMin = minOct;
        octaveMax = maxOct;
        rebuildNoteTable();
    }
}

void Quantizer::rebuildNoteTable()
{
    validNotes.clear();

    auto& intervals = getScaleIntervals();
    int scaleIdx = static_cast<int>(scale);
    if (scaleIdx < 0 || scaleIdx >= static_cast<int>(intervals.size()))
        scaleIdx = 0;

    const auto& scaleNotes = intervals[scaleIdx];

    for (int oct = octaveMin; oct <= octaveMax; ++oct)
    {
        for (int interval : scaleNotes)
        {
            int note = oct * 12 + rootNote + interval;
            if (note >= 0 && note <= 127)
                validNotes.push_back(note);
        }
    }

    std::sort(validNotes.begin(), validNotes.end());

    // Remove duplicates (shouldn't happen but safety)
    validNotes.erase(std::unique(validNotes.begin(), validNotes.end()), validNotes.end());

    // Fallback: if empty, use middle C
    if (validNotes.empty())
        validNotes.push_back(60);
}

int Quantizer::quantize(float value) const
{
    if (validNotes.empty())
        return 60;

    value = juce::jlimit(0.0f, 1.0f, value);
    int index = juce::roundToInt(value * static_cast<float>(validNotes.size() - 1));
    index = juce::jlimit(0, static_cast<int>(validNotes.size()) - 1, index);
    return validNotes[index];
}
