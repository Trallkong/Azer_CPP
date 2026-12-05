#include "LayerStack.h"

namespace Azer {

    LayerStack::LayerStack() {

    }

    LayerStack::~LayerStack() {

    }

    void LayerStack::PushLayer(Layer *layer) {
        m_Layers.insert(m_Layers.begin() + m_LayerInsertIndex, layer);
        m_LayerInsertIndex++;
    }

    Layer* LayerStack::PopLayer() {
        if (m_Layers.empty()) {
            return nullptr;
        }

        Layer* layer = m_Layers[m_LayerInsertIndex - 1];
        m_Layers.erase(m_Layers.begin() + m_LayerInsertIndex - 1);
        m_LayerInsertIndex--;
        return layer;
    }

    void LayerStack::PushOverlay(Layer *overlay) {
        m_Layers.push_back(overlay);
    }

    Layer * LayerStack::PopOverlay() {
        if (m_Layers.empty()) {
            return nullptr;
        }

        if (m_LayerInsertIndex <= m_Layers.size()) {
            return nullptr;
        }

        Layer* layer = m_Layers.back();
        m_Layers.pop_back();
        return layer;
    }
}
