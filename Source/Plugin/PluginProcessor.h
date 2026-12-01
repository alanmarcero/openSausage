#pragma once

#include "MidiCcMapping.h"
#include "ABCompare.h"
#include "PresetLibrary.h"
#include "SauceRack.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <atomic>
#include <vector>

struct SausageRecipe {
    const char* name;
    float fatness, color, space, size, rise, riseMix, width, spread, output;
    float satMix = 100.0f, satDynamics = 100.0f, satFocus = 0.0f, preDelay = 0.0f, masterMix = 100.0f, softClip = 0.0f;
};

class SausageProcessor final : public juce::AudioProcessor, private juce::AsyncUpdater {
public:
    explicit SausageProcessor(juce::File presetFolder = PresetLibrary::userDirectory("openSausage"));
    ~SausageProcessor() override;
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlockBypassed(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "openSausage"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 12.0; }
    int getNumPrograms() override;
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram(int) override;
    const juce::String getProgramName(int) override;
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorParameter* getBypassParameter() const override;
    void applyRecipe(int index);
    void loadParameterTree(const juce::ValueTree&, const juce::String& presetName);
    juce::ValueTree copyParameterTree();
    bool isParamLocked(const juce::String& paramId) const noexcept;
    void setParamLocked(const juce::String& paramId, bool locked) noexcept;
    void unlockAllParams() noexcept;
    bool hasAnyLockedParam() const noexcept;
    static const std::vector<SausageRecipe>& factoryRecipes();
    juce::AudioProcessorValueTreeState parameters;
    MidiCcMapping midiCc {parameters};
    ParameterUndo history;
    ABCompare compare;
    PresetLibrary presets;
    std::atomic<float> beatPhase {-1.0f};
    // Peaks since the editor last read them with exchange().
    std::atomic<float> inputPeak {0.0f}, outputPeak {0.0f};
    std::atomic<float> gainReduction {0.0f};
    // The last editor width. 0 opens the editor at its design size.
    std::atomic<int> editorWidth {0};
private:
    struct MusicalClock { double ppq = 0, tempo = 120, quartersPerBar = 4; bool running = true; };
    sausage::Rack rack;
    double visualQuarter = 0.0, clockRate = 44100.0;
    int currentProgram = 0;
    MusicalClock readClock(int samples);
    void handleAsyncUpdate() override;
    static constexpr int parameterCount = 22;
    static int paramIndex(const juce::String& paramId) noexcept;
    std::array<std::atomic<float>*, parameterCount> values {};
    std::array<std::atomic<bool>, parameterCount> lockedParams {};
    sausage::RackSettings settings(bool hostBypassed = false) const noexcept;
    void process(juce::AudioBuffer<float>&, const juce::MidiBuffer&, bool hostBypassed);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SausageProcessor)
};
