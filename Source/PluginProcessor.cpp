#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
choloromaAudioProcessor::choloromaAudioProcessor()
    : AudioProcessor (BusesProperties()
                      .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

choloromaAudioProcessor::~choloromaAudioProcessor()
{
}

const juce::String choloromaAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool choloromaAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool choloromaAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool choloromaAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double choloromaAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int choloromaAudioProcessor::getNumPrograms()
{
    return 1;
}

int choloromaAudioProcessor::getCurrentProgram()
{
    return 0;
}

void choloromaAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String choloromaAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void choloromaAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

void choloromaAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (sampleRate, samplesPerBlock);
}

void choloromaAudioProcessor::releaseResources()
{
}

bool choloromaAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

void choloromaAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                              juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // This is where you'd add your audio processing code
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
        juce::ignoreUnused (channelData);
    }
}

bool choloromaAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* choloromaAudioProcessor::createEditor()
{
    return new choloromaAudioProcessorEditor (*this);
}

void choloromaAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    juce::ignoreUnused (destData);
}

void choloromaAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    juce::ignoreUnused (data, sizeInBytes);
}

//==============================================================================
// Path Helper Functions - Use macOS Application Support (no permission prompts)
//
// These functions provide standard paths for plugin data following Apple's
// Human Interface Guidelines. Using Application Support prevents permission
// dialogs during installation.
//
// Example usage:
//   auto samplesDir = choloromaAudioProcessor::getSamplesPath();
//   if (!samplesDir.exists())
//       samplesDir.createDirectory();
//

juce::File choloromaAudioProcessor::getApplicationSupportPath()
{
    auto appSupport = juce::File::getSpecialLocation(
        juce::File::userApplicationDataDirectory
    );

    auto projectFolder = appSupport.getChildFile(JucePlugin_Name);

    // Create if doesn't exist
    if (!projectFolder.exists())
        projectFolder.createDirectory();

    return projectFolder;
}

juce::File choloromaAudioProcessor::getSamplesPath()
{
    auto samplesDir = getApplicationSupportPath().getChildFile("Samples");

    if (!samplesDir.exists())
        samplesDir.createDirectory();

    return samplesDir;
}

juce::File choloromaAudioProcessor::getPresetsPath()
{
    auto presetsDir = getApplicationSupportPath().getChildFile("Presets");

    if (!presetsDir.exists())
        presetsDir.createDirectory();

    return presetsDir;
}

juce::File choloromaAudioProcessor::getUserDataPath()
{
    auto userDataDir = getApplicationSupportPath().getChildFile("UserData");

    if (!userDataDir.exists())
        userDataDir.createDirectory();

    return userDataDir;
}

juce::File choloromaAudioProcessor::getLogsPath()
{
    // Logs go to ~/Library/Logs/PluginName (standard macOS location)
    auto home = juce::File::getSpecialLocation(juce::File::userHomeDirectory);
    auto logsDir = home.getChildFile("Library").getChildFile("Logs").getChildFile(JucePlugin_Name);

    if (!logsDir.exists())
        logsDir.createDirectory();

    return logsDir;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new choloromaAudioProcessor();
}
