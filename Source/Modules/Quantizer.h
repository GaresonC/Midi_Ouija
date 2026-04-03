#pragma once
#include <JuceHeader.h>
#include <vector>

class Quantizer
{
public:
    enum class Scale
    {
        Chromatic, Major, NaturalMinor, MajorPentatonic, MinorPentatonic,
        Blues, Dorian, Mixolydian, Phrygian, Lydian, WholeTone, HarmonicMinor,
        NumScales
    };

    void setRootNote(int root);     // 0..11 (C=0)
    void setScale(Scale s);
    void setOctaveRange(int minOct, int maxOct);

    int quantize(float value) const; // value 0..1 → MIDI note number

    static juce::StringArray getScaleNames();

private:
    void rebuildNoteTable();

    int rootNote = 0;
    Scale scale = Scale::Major;
    int octaveMin = 3;
    int octaveMax = 5;

    std::vector<int> validNotes;

    static const std::vector<std::vector<int>>& getScaleIntervals();
};
