#pragma once

#include <variant>

#include <functional>
#include <inplace_vector>

namespace SimpleVulkanRenderer {

    struct WindowResize { int width; int height; };
    struct WindowClose  {};
    struct KeyPressed   { int key; int scancode; int mods; bool repeat; };
    struct KeyReleased  { int key; int scancode; int mods; };
    struct MouseMoved   { double x; double y; };
    struct MouseButton  { int button; int action; int mods; };
    struct MouseScroll  { double xOffset; double yOffset; };

    using Event = std::variant<
        WindowResize,
        WindowClose,
        KeyPressed,
        KeyReleased,
        MouseMoved,
        MouseButton,
        MouseScroll
    >;

    template<class... Ts>
    struct Overloaded : Ts... { using Ts::operator()...; };

    template<typename T, typename Variant>
    struct VariantIndex;

    template<typename T, typename... Ts>
    struct VariantIndex<T, std::variant<Ts...>>
    {
        static constexpr std::size_t value = []() consteval {
            std::size_t idx = 0;
            ((std::is_same_v<T, Ts> ? true : (++idx, false)) || ...);
            return idx;
        }();
    };

    template<std::size_t MaxQueueSize = 1024>
    class EventBus
    {
    public:
        template<typename E>
        using Listener = std::move_only_function<bool(const E&)>;

        template<typename E>
        void Subscribe(Listener<E> listener) {
            get_listeners<E>().push_back(std::move(listener));
        }

        template<typename E>
        bool Enqueue(E&& event) {
            return queue_.try_push_back(Event{std::forward<E>(event)}).has_value();
        }

        template<typename E>
        void emit(const E& event) {
            for (auto& listener : get_listeners<E>()) {
                if (listener(event)) {
                    break;;
                }
            }
        }

        void DispatchAll() {
            for (auto& event : queue_) {
                event.visit([this](const auto& concrete_event) {
                   this->emit(concrete_event);
                });
            }
            queue_.clear();
        }

        void InspectQueue(std::function_ref<void(const Event&)> inspector) const {
            for (const auto& event : queue_) {
                inspector(event);
            }
        }

    private:
        template<typename... Ts>
        static auto make_listener_storage(std::variant<Ts...>*)
            -> std::tuple<std::vector<Listener<Ts>>...>;

        using ListenerStorage = decltype(make_listener_storage(static_cast<Event*>(nullptr)));

        template<typename E>
        auto& get_listeners() {
            return std::get<VariantIndex<E, Event>::value>(listeners_);
        }

        ListenerStorage listeners_;
        std::inplace_vector<Event, MaxQueueSize> queue_;
    };
}
