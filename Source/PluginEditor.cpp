#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
choloromaAudioProcessorEditor::choloromaAudioProcessorEditor (choloromaAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    juce::ignoreUnused (processorRef);
    setSize (400, 300);
}

choloromaAudioProcessorEditor::~choloromaAudioProcessorEditor()
{
}

void choloromaAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
    g.drawFittedText ("Hello World!", getLocalBounds(), juce::Justification::centred, 1);
}

void choloromaAudioProcessorEditor::resized()
{
    // This is where you'd lay out your UI components
}
