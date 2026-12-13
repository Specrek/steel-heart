
#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/canvas_item.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

    /// Кнопка отключения целевого лазера и отображения состояния.
    class LaserButton : public Node2D {
        GDCLASS(LaserButton, Node2D);

    private:
        String item_id = "";
        NodePath target_laser_path;

        bool player_in_range = false;
        bool activated = false;

        enum ActivationPhase {
            PHASE_IDLE,
            PHASE_WAIT_PLAYER,
            PHASE_WAIT_BUTTON
        };

        ActivationPhase phase = PHASE_IDLE;

        AnimatedSprite2D* button_sprite = nullptr;
        CanvasItem* hint_background = nullptr;
        CanvasItem* hint_label = nullptr;
        Area2D* interaction_area = nullptr;

        Node* activation_player = nullptr;

        /// Показывает или обновляет подсказку взаимодействия.
        /// @param value Новое значение или состояние.
        void show_hint(bool value);
        /// Отключает связанный лазер.
        void disable_target_laser();
        /// Запускает анимацию кнопки.
        void start_button_animation();

        /// Обрабатывает вход тела в область взаимодействия.
        /// @param body Тело, вызвавшее событие.
        void _on_interaction_area_body_entered(Node* body);
        /// Обрабатывает выход тела из области взаимодействия.
        /// @param body Тело, вызвавшее событие.
        void _on_interaction_area_body_exited(Node* body);
        /// Обрабатывает завершение анимации кнопки.
        void _on_button_animation_finished();

    protected:
        /// Регистрирует методы и свойства в Godot.
        /// @return Запрошенное значение.
        static void _bind_methods();

    public:
        /// Инициализирует узел при входе в дерево сцены.
        void _ready() override;
        /// Обрабатывает очередной кадр.
        /// @param delta Время с предыдущего кадра, в секундах.
        void _process(double delta) override;

        /// Устанавливает идентификатор предмета.
        /// @param value идентификатор предмета.
        void set_item_id(const String& value);
        /// Возвращает идентификатор предмета.
        /// @return идентификатор предмета.
        String get_item_id() const;

        /// Устанавливает путь к управляемому лазеру.
        /// @param value путь к управляемому лазеру.
        void set_target_laser_path(const NodePath& value);
        /// Возвращает путь к управляемому лазеру.
        /// @return путь к управляемому лазеру.
        NodePath get_target_laser_path() const;

        /// Активирует кнопку лазера.
        void activate_button();
        /// Применяет исходное состояние кнопки.
        void apply_default_state();
        /// Применяет активированное состояние кнопки.
        void apply_activated_state();
    };

}
