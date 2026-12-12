#pragma once

#include "PluginProcessor.h"
#include <juce_audio_processors/juce_audio_processors.h>

//==============================================================================
/**
*/
class choloromaAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit choloromaAudioProcessorEditor (choloromaAudioProcessor&);
    ~choloromaAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    choloromaAudioProcessor& processorRef;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (choloromaAudioProcessorEditor)
};
