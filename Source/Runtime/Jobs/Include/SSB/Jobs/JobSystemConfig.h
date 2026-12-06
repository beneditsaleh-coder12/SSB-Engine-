#pragma once

#include <cstddef>

namespace SSB
{
    struct JobSystemConfig
    {
        // 0 signifie : détection automatique du nombre de threads.
        std::size_t WorkerCount = 0;

        // Permet de réserver de la capacité pour la file d'attente.
        std::size_t InitialQueueCapacity = 256;
    };
}
