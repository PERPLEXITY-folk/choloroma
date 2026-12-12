#pragma once
#include <PluginProcessor.h>

// Helper to run test code within the context of a plugin editor.
// Creates a processor, opens its editor, runs the test, then cleans up.
//
// Example usage:
//   runWithinPluginEditor ([&] (choloromaAudioProcessor& plugin) {
//       auto* editor = plugin.getActiveEditor();
//       REQUIRE (editor != nullptr);
//   });
[[maybe_unused]] static void runWithinPluginEditor (const std::function<void (choloromaAudioProcessor& plugin)>& testCode)
{
    choloromaAudioProcessor plugin;
    const auto editor = plugin.createEditorIfNeeded();

    testCode (plugin);

    plugin.editorBeingDeleted (editor);
    delete editor;
}
