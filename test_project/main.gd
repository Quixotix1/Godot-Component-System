extends Node2D

var health_component: HealthComponent

func _ready() -> void:
	health_component = HealthComponent.new();
	health_component.took_damage.connect(print_current_health)
	health_component.recovered_damage.connect(print_current_health)
	health_component.dead.connect(die)
	test_plugin_functionality()

func test_plugin_functionality()->void:
	
	health_component.set_max_health(5, true)
	health_component.take_damage(4)
	health_component.take_damage(-3)
	health_component.recover_damage(3)
	health_component.revive(1)
	health_component.take_damage(4)
	health_component.recover_damage(1)
	health_component.revive(1)
	health_component.recover_damage(1)

func print_current_health(current_health: int):
	print("I am now at " + str(current_health))

func die():
	print("I died!")
