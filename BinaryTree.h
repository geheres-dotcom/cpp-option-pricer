#pragma once
#include <vector>

template <typename T>
class BinaryTree {

public:
	int _depth = 0;

public:
	std::vector<std::vector<T>> _tree;

public:
	void setDepth(int n) {
		if (n < 0) {
			throw std::invalid_argument("Depth must be positive.");
		}

		_tree.clear();
		_tree.resize(n);

		for (int k = 0; k < n; k++) {
			_tree[k].assign(k + 1, T());
		}
		_depth = n;
	}

	void setNode(int n, int i, const T& x) {
		if (n > _depth) {
			throw std::invalid_argument("Index out of bound.");
		}
		if (i < 0 || i > n || i >= _tree[n].size()) {
			throw std::invalid_argument("Index out of bound.");
		}
		_tree[n][i] = x;
	}

	T getNode(int n, int i) const {
		if (n > _depth) {
			throw std::invalid_argument("Index out of bound.");
		}
		if (i > n || i >= _tree[n].size()) {
			throw std::invalid_argument("Index out of bound.");
		}
		return _tree[n][i];
	}

	void display() {
		for (int n = 0; n < _depth; n++) {
			for (int i = 0; i <= n; i++) {
				std::cout << _tree[n][i] << " ";
			}
			std::cout << std::endl;
		}
		std::cout << "\n\n\n" << std::endl;
		for (int n = 0; n < _depth; n++) {
			for (int k = 1; k < _depth - n; k++) {
				std::cout << "   ";
			}

			int val0 = static_cast<int>(_tree[n][0]);

			if (val0 < 10) {
				std::cout << "   ";
			}
			else if (val0 < 100) {
				std::cout << "  ";
			}
			else if (val0 < 1000) {
				std::cout << " ";
			}
			for (int i = 0; i <= n; i++) {
				std::cout << _tree[n][i];

				int vali = static_cast<int>(_tree[n][i]);

				if (vali < 10) {
					std::cout << "     ";
				}
				else if (vali < 100) {
					std::cout << "    ";
				}
				else if (vali < 1000) {
					std::cout << "   ";
				}
			}
			std::cout << std::endl;

			for (int l = 1; l < _depth - n; l++) {
				std::cout << "   ";
			}
			std::cout << " ";
			for (int k = 0; k < n + 1; k++) {
				if (n == _depth - 1) {
					break;
				}
				std::cout << "/   \\ ";
			}
			std::cout << std::endl;
		}
	}
};