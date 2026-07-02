#pragma once

#include <juce_core/juce_core.h>
#include "BinaryData.h"

/**
    Catalogo dos efeitos sonoros embutidos no binario (os .ogg de Assets/sounds,
    gerados pelo juce_add_binary_data). Indexa por posicao e resolve o nome
    original do arquivo — o BinaryData mangla os simbolos (anime-wow.ogg ->
    animewow_ogg), entao a lista de nomes originais e a fonte da verdade.
*/
namespace SoundLibrary
{
    inline int count() { return BinaryData::namedResourceListSize; }

    /** Nome original do arquivo (ex.: "anime-wow.ogg"). */
    inline juce::String fileName (int index)
    {
        if (! juce::isPositiveAndBelow (index, count()))
            return {};
        return juce::String (BinaryData::originalFilenames[index]);
    }

    /** Nome de exibicao: sem extensao, hifens viram espacos ("anime wow"). */
    inline juce::String displayName (int index)
    {
        return fileName (index).upToLastOccurrenceOf (".", false, false)
                               .replaceCharacter ('-', ' ');
    }

    /** Dados crus do som embutido; retorna nullptr se o indice for invalido. */
    inline const void* data (int index, int& dataSize)
    {
        dataSize = 0;
        if (! juce::isPositiveAndBelow (index, count()))
            return nullptr;
        return BinaryData::getNamedResource (BinaryData::namedResourceList[index], dataSize);
    }

    /** Indice pelo nome do arquivo original, ou -1 se nao existir. */
    inline int indexOf (const juce::String& originalFileName)
    {
        for (int i = 0; i < count(); ++i)
            if (fileName (i) == originalFileName)
                return i;
        return -1;
    }
}
