#pragma once

#include <godot_cpp/classes/node.hpp>

namespace godot {

	/// Вспомогательный узел для проверки подключения GDExtension.
	class TestNode : public Node {
		GDCLASS(TestNode, Node);

	protected:
		/// Регистрирует методы и свойства в Godot.
		/// @return Запрошенное значение.
		static void _bind_methods();

	public:
		/// Создаёт или освобождает экземпляр узла.
		TestNode();
		/// Создаёт или освобождает экземпляр узла.
		~TestNode();

		/// Инициализирует узел при входе в дерево сцены.
		void _ready() override;
	};

}