#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <memory>
#include <new>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#if __has_include(<inplace_vector>)
#include <inplace_vector>
#endif

namespace Azer {

    namespace detail {
#ifdef __cpp_lib_inplace_vector
        template<typename T, std::size_t Capacity>
        using InplaceVector = std::inplace_vector<T, Capacity>;
#else
        template<typename T, std::size_t Capacity>
        class InplaceVector
        {
        public:
            InplaceVector() = default;

            ~InplaceVector() {
                clear();
            }

            InplaceVector(const InplaceVector& other) {
                for (const auto& elem : other) {
                    try_push_back(elem);
                }
            }

            InplaceVector& operator=(const InplaceVector& other) {
                if (this != &other) {
                    clear();
                    for (const auto& elem : other) {
                        try_push_back(elem);
                    }
                }
                return *this;
            }

            InplaceVector(InplaceVector&& other) noexcept(std::is_nothrow_move_constructible_v<T>) {
                for (auto& elem : other) {
                    try_push_back(std::move(elem));
                }
                other.clear();
            }

            InplaceVector& operator=(InplaceVector&& other) noexcept(std::is_nothrow_move_constructible_v<T>) {
                if (this != &other) {
                    clear();
                    for (auto& elem : other) {
                        try_push_back(std::move(elem));
                    }
                    other.clear();
                }
                return *this;
            }

            T* try_push_back(const T& value) {
                if (size_ >= Capacity) {
                    return nullptr;
                }
                T* ptr = std::construct_at(data() + size_, value);
                ++size_;
                return ptr;
            }

            T* try_push_back(T&& value) {
                if (size_ >= Capacity) {
                    return nullptr;
                }
                T* ptr = std::construct_at(data() + size_, std::move(value));
                ++size_;
                return ptr;
            }

            void clear() noexcept {
                std::destroy_n(data(), size_);
                size_ = 0;
            }

            T* data() noexcept {
                return std::launder(reinterpret_cast<T*>(storage_));
            }

            const T* data() const noexcept {
                return std::launder(reinterpret_cast<const T*>(storage_));
            }

            T* begin() noexcept { return data(); }
            T* end() noexcept { return data() + size_; }
            const T* begin() const noexcept { return data(); }
            const T* end() const noexcept { return data() + size_; }

            std::size_t size() const noexcept { return size_; }
            bool empty() const noexcept { return size_ == 0; }
            static constexpr std::size_t capacity() noexcept { return Capacity; }

        private:
            alignas(T) std::byte storage_[Capacity > 0 ? Capacity * sizeof(T) : 1];
            std::size_t size_ = 0;
        };
#endif
    }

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
            return queue_.try_push_back(Event{std::forward<E>(event)}) != nullptr;
        }

        template<typename E>
        void emit(const E& event) {
            for (auto& listener : get_listeners<E>()) {
                if (listener(event)) {
                    break;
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

#ifdef __cpp_lib_function_ref
        void InspectQueue(std::function_ref<void(const Event&)> inspector) const {
#else
        template<std::invocable<const Event&> F>
        void InspectQueue(F&& inspector) const {
#endif
            for (const auto& event : queue_) {
                std::invoke(inspector, event);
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
        detail::InplaceVector<Event, MaxQueueSize> queue_;
    };
}
