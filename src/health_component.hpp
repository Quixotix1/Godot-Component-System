#pragma once

#include "godot_cpp/classes/ref_counted.hpp"

class HealthComponent : public godot::RefCounted {
    GDCLASS(HealthComponent, godot::RefCounted)

protected:
    static void _bind_methods();
private:
    bool is_dead = false;
    int max_health = -1;
    int current_health = -1;

    int get_max_health() const;
    void set_max_health(const int &health, bool also_set_current_health);
    void override_max_health(const int &health);

    void take_damage(int amount);
    void recover_damage(int amount);
    void revive(int revived_health);
};

