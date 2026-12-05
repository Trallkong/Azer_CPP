#pragma once

#include <vector>

#include "Base.h"
#include "../../include/Azer/base/Layer.h"

namespace Azer {

    class LayerStack
    {
    public:
        LayerStack();
        ~LayerStack();

        void PushLayer(Layer* layer);
        Layer* PopLayer();

        void PushOverlay(Layer* overlay);
        Layer* PopOverlay();

        std::vector<Layer*>::iterator           begin()     { return m_Layers.begin(); }
        std::vector<Layer*>::iterator           end()       { return m_Layers.end(); }
        std::vector<Layer*>::reverse_iterator   rbegin()    { return m_Layers.rbegin(); }
        std::vector<Layer*>::reverse_iterator   rend()      { return m_Layers.rend(); }

    private:
        std::vector<Layer*> m_Layers;
        uint32_t m_LayerInsertIndex = 0;
    };
}