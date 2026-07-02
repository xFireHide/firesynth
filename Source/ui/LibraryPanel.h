#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "SynthLookAndFeel.h"
#include "FxPadComponent.h"
#include "../SoundLibrary.h"
#include "../dsp/VoiceFX.h"

/**
    Coluna lateral com as duas bibliotecas do FireSynth:

      - VOICE FX: os 7 chips de efeito de voz (arraste ate um pad; clique no pad
        liga/desliga o efeito no microfone);
      - SONS: os efeitos sonoros embutidos no binario (SoundLibrary), com busca.
        Arraste um som ate um pad para carrega-lo (descricao do drag = "snd:<indice>").

    Todo drag&drop e interno: o editor e o juce::DragAndDropContainer.
*/
class LibraryPanel : public juce::Component
{
public:
    LibraryPanel()
    {
        title.setText ("BIBLIOTECA", juce::dontSendNotification);
        title.setFont (juce::Font (juce::FontOptions().withHeight (13.0f).withStyle ("Bold")));
        title.setColour (juce::Label::textColourId, juce::Colour (SynthLookAndFeel::textCol));
        addAndMakeVisible (title);

        fxLabel.setText ("VOICE FX  (arraste p/ um pad)", juce::dontSendNotification);
        styleSectionLabel (fxLabel);
        addAndMakeVisible (fxLabel);

        for (int i = 0; i < VoiceFX::kNumFx; ++i)
        {
            auto& chip = fxChips[(size_t) i];
            chip.fxIndex = i;
            chip.label   = VoiceFX::displayName (i);
            addAndMakeVisible (chip);
        }

        soundsLabel.setText ("SONS  (" + juce::String (SoundLibrary::count()) + ")",
                             juce::dontSendNotification);
        styleSectionLabel (soundsLabel);
        addAndMakeVisible (soundsLabel);

        search.setTextToShowWhenEmpty ("buscar...", juce::Colours::grey);
        search.setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff1b1e23));
        search.setColour (juce::TextEditor::textColourId, juce::Colour (SynthLookAndFeel::textCol));
        search.setColour (juce::TextEditor::outlineColourId, juce::Colour (0xff3a3f47));
        search.setFont (juce::Font (juce::FontOptions().withHeight (12.0f)));
        search.onTextChange = [this] { content.setFilter (search.getText()); };
        addAndMakeVisible (search);

        viewport.setViewedComponent (&content, false);
        viewport.setScrollBarsShown (true, false);
        viewport.getVerticalScrollBar().setColour (juce::ScrollBar::thumbColourId,
                                                   juce::Colour (0xff3a3f47));
        addAndMakeVisible (viewport);
    }

    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (juce::Colour (0xff202329)); // um passo mais escuro que os paineis
        g.fillRoundedRectangle (r, 8.0f);
        g.setColour (juce::Colour (0xff3a3f47));
        g.drawRoundedRectangle (r.reduced (0.5f), 8.0f, 1.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (8);

        title.setBounds (area.removeFromTop (20));
        area.removeFromTop (4);

        fxLabel.setBounds (area.removeFromTop (14));
        area.removeFromTop (2);

        // Chips de FX em grade de 2 colunas.
        const int chipH = 24, chipRows = (VoiceFX::kNumFx + 1) / 2;
        auto chipArea = area.removeFromTop (chipRows * chipH);
        const int chipW = chipArea.getWidth() / 2;
        for (int i = 0; i < VoiceFX::kNumFx; ++i)
            fxChips[(size_t) i].setBounds (chipArea.getX() + (i % 2) * chipW,
                                           chipArea.getY() + (i / 2) * chipH,
                                           chipW, chipH);
        area.removeFromTop (8);

        soundsLabel.setBounds (area.removeFromTop (14));
        area.removeFromTop (2);
        search.setBounds (area.removeFromTop (22));
        area.removeFromTop (4);

        viewport.setBounds (area);
        content.setRowWidth (area.getWidth() - viewport.getScrollBarThickness());
    }

private:
    static void styleSectionLabel (juce::Label& l)
    {
        l.setFont (juce::Font (juce::FontOptions().withHeight (11.0f).withStyle ("Bold")));
        l.setColour (juce::Label::textColourId, juce::Colours::lightgrey);
    }

    /** Uma linha da lista de sons: arrastavel ate um pad ("snd:<indice>"). */
    struct SoundItem : public juce::Component
    {
        explicit SoundItem (int soundIndex)
            : index (soundIndex), name (SoundLibrary::displayName (soundIndex)) {}

        void mouseDrag (const juce::MouseEvent&) override
        {
            if (auto* container = juce::DragAndDropContainer::findParentDragContainerFor (this))
                if (! container->isDragAndDropActive())
                    container->startDragging ("snd:" + juce::String (index), this);
        }

        void mouseEnter (const juce::MouseEvent&) override { over = true;  repaint(); }
        void mouseExit  (const juce::MouseEvent&) override { over = false; repaint(); }

        void paint (juce::Graphics& g) override
        {
            auto r = getLocalBounds().toFloat().reduced (0.0f, 1.0f);
            g.setColour (juce::Colour (SynthLookAndFeel::panel).brighter (over ? 0.18f : 0.0f));
            g.fillRoundedRectangle (r, 4.0f);
            if (over)
            {
                g.setColour (juce::Colour (SynthLookAndFeel::accent).withAlpha (0.9f));
                g.drawRoundedRectangle (r.reduced (0.5f), 4.0f, 1.0f);
            }

            g.setColour (juce::Colour (SynthLookAndFeel::accent).withAlpha (0.75f));
            g.fillRoundedRectangle (r.removeFromLeft (3.0f).reduced (0.0f, 3.0f), 1.5f);

            g.setColour (juce::Colour (SynthLookAndFeel::textCol).withAlpha (over ? 1.0f : 0.85f));
            g.setFont (juce::Font (juce::FontOptions().withHeight (11.0f)));
            g.drawFittedText (name, getLocalBounds().reduced (8, 0), juce::Justification::centredLeft, 1);
        }

        const int          index;
        const juce::String name;
        bool               over = false;
    };

    /** Conteudo rolavel: cria uma linha por som e re-empilha as visiveis no filtro. */
    struct SoundListContent : public juce::Component
    {
        SoundListContent()
        {
            for (int i = 0; i < SoundLibrary::count(); ++i)
                addAndMakeVisible (items.add (new SoundItem (i)));
        }

        void setRowWidth (int newWidth)
        {
            rowWidth = juce::jmax (40, newWidth);
            relayout();
        }

        void setFilter (const juce::String& text)
        {
            filter = text.trim().toLowerCase();
            relayout();
        }

        void relayout()
        {
            int y = 0;
            for (auto* item : items)
            {
                const bool visible = filter.isEmpty() || item->name.containsIgnoreCase (filter);
                item->setVisible (visible);
                if (visible)
                {
                    item->setBounds (0, y, rowWidth, kRowH);
                    y += kRowH + 2;
                }
            }
            setSize (rowWidth, y);
        }

        static constexpr int kRowH = 20;
        juce::OwnedArray<SoundItem> items;
        juce::String filter;
        int rowWidth = 180;
    };

    juce::Label      title, fxLabel, soundsLabel;
    std::array<FxChip, VoiceFX::kNumFx> fxChips;
    juce::TextEditor search;
    juce::Viewport   viewport;
    SoundListContent content;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LibraryPanel)
};
