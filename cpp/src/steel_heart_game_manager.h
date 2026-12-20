#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/vector2.hpp>

namespace godot {

// Class name intentionally differs from autoload name "GameManager".
/// Глобальное состояние игры: энергия, модули, чекпоинт и настройки.
class SteelHeartGameManager : public Node {
    GDCLASS(SteelHeartGameManager, Node);

private:
    double max_energy = 150.0;
    double energy = 180.0;
    double checkpoint_energy = 180.0;

    bool has_double_jump = false;
    bool has_flight = false;
    bool has_gun = false;
    bool intro_watched = false;

    Vector2 checkpoint_position = Vector2(0, 0);
    Array collected_items;
    Array destroyed_enemies;
    Array checkpoint_destroyed_enemies;

    bool checkpoint_has_double_jump = false;
    bool checkpoint_has_flight = false;
    bool checkpoint_has_gun = false;
    Array checkpoint_collected_items;

    double master_volume = 100.0;
    double music_volume = 100.0;
    double sfx_volume = 100.0;
    int resolution_index = 0;
    bool fullscreen_enabled = false;
    bool vsync_enabled = true;

    // This is assigned by Player.gd in _ready(). Look up a living player
    // via the "player" group before using it after a scene reload.
    Node *assigned_player = nullptr;

protected:
    /// Регистрирует методы и свойства в Godot.
    /// @return Запрошенное значение.
    static void _bind_methods();

public:
    /// Устанавливает максимум энергии.
    /// @param value максимум энергии.
    void set_max_energy(double value);
    /// Возвращает максимум энергии.
    /// @return максимум энергии.
    double get_max_energy() const;
    /// Устанавливает текущая энергия.
    /// @param value текущая энергия.
    void set_energy(double value);
    /// Возвращает текущая энергия.
    /// @return текущая энергия.
    double get_energy() const;
    /// Устанавливает энергия в чекпоинте.
    /// @param value энергия в чекпоинте.
    void set_checkpoint_energy(double value);
    /// Возвращает энергия в чекпоинте.
    /// @return энергия в чекпоинте.
    double get_checkpoint_energy() const;

    /// Устанавливает доступность двойного прыжка.
    /// @param value доступность двойного прыжка.
    void set_has_double_jump(bool value);
    /// Возвращает доступность двойного прыжка.
    /// @return доступность двойного прыжка.
    bool get_has_double_jump() const;
    /// Устанавливает доступность полёта.
    /// @param value доступность полёта.
    void set_has_flight(bool value);
    /// Возвращает доступность полёта.
    /// @return доступность полёта.
    bool get_has_flight() const;
    /// Устанавливает доступность стрельбы.
    /// @param value доступность стрельбы.
    void set_has_gun(bool value);
    /// Возвращает доступность стрельбы.
    /// @return доступность стрельбы.
    bool get_has_gun() const;
    /// Устанавливает флаг просмотра вступления.
    /// @param value флаг просмотра вступления.
    void set_intro_watched(bool value);
    /// Возвращает флаг просмотра вступления.
    /// @return флаг просмотра вступления.
    bool get_intro_watched() const;

    /// Устанавливает позиция контрольной точки.
    /// @param value позиция контрольной точки.
    void set_checkpoint_position(Vector2 value);
    /// Возвращает позиция контрольной точки.
    /// @return позиция контрольной точки.
    Vector2 get_checkpoint_position() const;

    /// Устанавливает идентификаторы собранных предметов.
    /// @param value идентификаторы собранных предметов.
    void set_collected_items(const Array &value);
    /// Возвращает идентификаторы собранных предметов.
    /// @return идентификаторы собранных предметов.
    Array get_collected_items() const;
    /// Устанавливает идентификаторы уничтоженных противников.
    /// @param value идентификаторы уничтоженных противников.
    void set_destroyed_enemies(const Array &value);
    /// Возвращает идентификаторы уничтоженных противников.
    /// @return идентификаторы уничтоженных противников.
    Array get_destroyed_enemies() const;
    /// Устанавливает сохранённые в чекпоинте уничтоженные противники.
    /// @param value сохранённые в чекпоинте уничтоженные противники.
    void set_checkpoint_destroyed_enemies(const Array &value);
    /// Возвращает сохранённые в чекпоинте уничтоженные противники.
    /// @return сохранённые в чекпоинте уничтоженные противники.
    Array get_checkpoint_destroyed_enemies() const;
    /// Устанавливает сохранённые в чекпоинте собранные предметы.
    /// @param value сохранённые в чекпоинте собранные предметы.
    void set_checkpoint_collected_items(const Array &value);
    /// Возвращает сохранённые в чекпоинте собранные предметы.
    /// @return сохранённые в чекпоинте собранные предметы.
    Array get_checkpoint_collected_items() const;

    /// Устанавливает сохранённая доступность двойного прыжка.
    /// @param value сохранённая доступность двойного прыжка.
    void set_checkpoint_has_double_jump(bool value);
    /// Возвращает сохранённая доступность двойного прыжка.
    /// @return сохранённая доступность двойного прыжка.
    bool get_checkpoint_has_double_jump() const;
    /// Устанавливает сохранённая доступность полёта.
    /// @param value сохранённая доступность полёта.
    void set_checkpoint_has_flight(bool value);
    /// Возвращает сохранённая доступность полёта.
    /// @return сохранённая доступность полёта.
    bool get_checkpoint_has_flight() const;
    /// Устанавливает сохранённая доступность стрельбы.
    /// @param value сохранённая доступность стрельбы.
    void set_checkpoint_has_gun(bool value);
    /// Возвращает сохранённая доступность стрельбы.
    /// @return сохранённая доступность стрельбы.
    bool get_checkpoint_has_gun() const;

    /// Устанавливает общая громкость.
    /// @param value общая громкость.
    void set_master_volume(double value);
    /// Возвращает общая громкость.
    /// @return общая громкость.
    double get_master_volume() const;
    void set_music_volume(double value);
    double get_music_volume() const;
    void set_sfx_volume(double value);
    double get_sfx_volume() const;
    /// Устанавливает индекс разрешения.
    /// @param value индекс разрешения.
    void set_resolution_index(int value);
    /// Возвращает индекс разрешения.
    /// @return индекс разрешения.
    int get_resolution_index() const;
    /// Устанавливает полноэкранный режим.
    /// @param value полноэкранный режим.
    void set_fullscreen_enabled(bool value);
    /// Возвращает полноэкранный режим.
    /// @return полноэкранный режим.
    bool get_fullscreen_enabled() const;
    /// Устанавливает вертикальная синхронизация.
    /// @param value вертикальная синхронизация.
    void set_vsync_enabled(bool value);
    /// Возвращает вертикальная синхронизация.
    /// @return вертикальная синхронизация.
    bool get_vsync_enabled() const;

    /// Устанавливает ссылка на персонажа.
    /// @param value ссылка на персонажа.
    void set_player(Node *value);
    /// Возвращает ссылка на персонажа.
    /// @return ссылка на персонажа.
    Node *get_player() const;

    /// Применяет разблокированные модули к персонажу.
    void apply_player_modules();
    /// Сохраняет настройки.
    void save_settings();
    /// Загружает настройки.
    void load_settings();
    /// Восстанавливает настройки по умолчанию.
    void reset_settings_to_default();
    /// Сбрасывает состояние прохождения.
    void reset_run();
    /// Применяет настройки изображения.
    void apply_video_settings();
    /// Центрирует окно.
    void center_window();
    /// Применяет настройки звука.
    void apply_audio_settings();
    /// Сохраняет позицию и состояние контрольной точки.
    /// @param pos Позиция контрольной точки.
    void set_checkpoint(Vector2 pos);
    /// Восстанавливает состояние чекпоинта.
    void restore_checkpoint_state();
    /// Расходует указанное количество энергии.
    /// @param amount Количество энергии.
    void spend_energy(double amount);
    /// Пополняет энергию с ограничением max_energy.
    /// @param amount Количество энергии.
    void restore_energy(double amount);
    /// Открывает двойной прыжок.
    void unlock_double_jump();
    /// Открывает полёт.
    void unlock_flight();
    /// Открывает стрельбу.
    void unlock_gun();
};

} // namespace godot
