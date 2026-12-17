#include "health_component.hpp"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/gdextension_interface_loader.hpp"
#include "godot_cpp/core/property_info.hpp"

using namespace godot;

void HealthComponent::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("take_damage", "amount"), &HealthComponent::take_damage);
    ClassDB::bind_method(D_METHOD("recover_damage", "amount"), &HealthComponent::recover_damage);
    ClassDB::bind_method(D_METHOD("revive", "revived_health"), &HealthComponent::revive);

    // getters and setters
    ClassDB::bind_method(D_METHOD("get_max_health"), &HealthComponent::get_max_health);
    ClassDB::bind_method(D_METHOD("set_max_health", "health", "also_set_current_health"), &HealthComponent::set_max_health);
    ClassDB::bind_method(D_METHOD("override_max_health", "health"), &HealthComponent::override_max_health);

    // properties
    ADD_PROPERTY(
        PropertyInfo(
            Variant::INT, 
            "max_health", 
            PROPERTY_HINT_RANGE, 
            "0,INT_MAX,1"
        ), 
        "override_max_health", 
        "get_max_health"
    );
    ADD_SIGNAL(
        MethodInfo(
            "took_damage", 
            PropertyInfo(Variant::INT, "remaining_health")
        )
    );
    ADD_SIGNAL(
        MethodInfo(
            "recovered_damage", 
            PropertyInfo(Variant::INT, "remaining_health")
        )
    );
    ADD_SIGNAL(MethodInfo("dead"));
}

int HealthComponent::get_max_health() const
{
    if (max_health < 1) {
        gdextension_interface::print_error(
            "HealthComponent.max_health has not been initialized.",
            "HealthComponent.get_max_health()",
            "Godot-Component-System/src/health_component.cpp",
            23,
            true
        );
        return -1;
    }
    return max_health;
}

void HealthComponent::set_max_health(const int &health, bool also_set_current_health) 
{
    if (health < 1) {
        gdextension_interface::print_error(
            "HealthComponent.set_max_health parameter 'health' must be greater than zero.",
            "HealthComponent.set_max_health(health: int, also_set_current_health: bool)",
            "Godot-Component-System/src/health_component.cpp",
            38,
            true
        );
        return;
    }
    max_health = health;

    if (also_set_current_health) {
        current_health = health;
    }
    else if (current_health == -1) 
    {
        gdextension_interface::print_warning(
            "Warning: 'also_set_current_health' not enabled, but current_health has not been set. This may lead to undefined behaviour.",
            "HealthComponent.set_max_health(health: int, also_set_current_health: bool)",
            "Godot-Component-System/src/health_component.cpp",
            54,
            true
        );
    }
}

void HealthComponent::override_max_health(const int &health)
{
    gdextension_interface::print_warning(
        "Warning: Do not manually assign max_health unless strictly necessary. Use 'HealthComponent.set_max_health' for variable assignment.",
        "HealthComponent.override_max_health(health: int, also_set_current_health: bool)",
        "Godot-Component-System/src/health_component.cpp",
        66,
        true
    );
    max_health = health;
}

void HealthComponent::take_damage(int amount)
{
    if (is_dead) {
        gdextension_interface::print_warning(
            "Warning: HealthComponent.is_dead is true, but HealthComponent.take_damage is being used. Use 'HealthComponent.revive' to re-enable health modification.",
            "HealthComponent.take_damage(int amount)",
            "Godot-Component-System/src/health_component.cpp",
            38,
            true
        );
        return;
    }

    if (amount < 1) {
        gdextension_interface::print_error(
            "HealthComponent.take_damage parameter 'amount' must be greater than zero. Use 'HealthComponent.recover_damage' to increase current_health.",
            "HealthComponent.take_damage(int amount)",
            "Godot-Component-System/src/health_component.cpp",
            38,
            true
        );
        return;
    }

    current_health -= amount;
    emit_signal("took_damage", current_health);
    if (current_health <= 0) {
        current_health = 0;
        is_dead = true;
        emit_signal("dead");
    }
}

void HealthComponent::recover_damage(int amount)
{
    if (is_dead) {
        gdextension_interface::print_warning(
            "Warning: HealthComponent.is_dead is true, but HealthComponent.recover_damage is being used. Use 'HealthComponent.revive' to re-enable health modification.",
            "HealthComponent.take_damage(int amount)",
            "Godot-Component-System/src/health_component.cpp",
            38,
            true
        );
        return;
    }

    if (amount < 1) {
        gdextension_interface::print_error(
            "HealthComponent.take_damage parameter 'amount' must be greater than zero. Use 'HealthComponent.take_damage' to decrease current_health.",
            "HealthComponent.take_damage(int amount)",
            "Godot-Component-System/src/health_component.cpp",
            38,
            true
        );
        return;
    }
    current_health += amount;
    emit_signal("recovered_damage", current_health);
    if (current_health >= max_health) {
        current_health = max_health;
    }
}

void HealthComponent::revive(int revived_health) {
    if (!is_dead) {
        gdextension_interface::print_warning(
            "Warning: HealthComponent.is_dead is false, but HealthComponent.revive is being used. Use 'HealthComponent.take_damage' or 'HealthComponent.recover_damage' to modify health.",
            "HealthComponent.take_damage(int amount)",
            "Godot-Component-System/src/health_component.cpp",
            38,
            true
        );
        return;
    }

    current_health = revived_health;
    is_dead = false;
}
