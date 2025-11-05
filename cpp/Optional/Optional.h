#pragma once
#include <iostream>
#include <type_traits>
#include <stdexcept>

class nullopt_t {
public:
	constexpr explicit nullopt_t(int) {}
};
constexpr nullopt_t nullopt(0);

template <typename T, typename E = void>
class optional_storage {
public:
	union { char dummy_; T value; };
	bool has_value;
	optional_storage() :dummy_(0), has_value(false) {}
	optional_storage(const T& value) :value(value), has_value(true) {}
	~optional_storage() {
		if (has_value) {
			value.~T();
		}
	}
};

template <typename T>
class optional_storage <T, std::enable_if_t<std::is_trivially_destructible_v<T>>> {
public:
	union { char dummy_; T value; };
	bool has_value;

	optional_storage() : has_value(false) {};
	optional_storage(const T& value) :value(value), has_value(true) {}
	~optional_storage() = default;
};



template <typename T>
class Optional {
	optional_storage<T> storage;
public:
	Optional() = default;

	template<class... Args>
	void emplace(Args&&... args) {
		if (storage.has_value) {
			storage.value.~T();
		}
		new(&storage.value) T(std::forward<Args>(args)...);
		storage.has_value = true;
	}
	
	void reset() {
		if (storage.has_value) {
			storage.value.~T();
			storage.dummy_ = 0;
			storage.has_value = false;
		}
	}
	
	T& value() & {
		return (storage.has_value) ? storage.value : throw std::invalid_argument("Attempted to access the value of an empty Optional");
	}

	const T& value() const & {
		return (storage.has_value) ? storage.value : throw std::invalid_argument("Attempted to access the value of an empty Optional");

	}

	const T& value() && {
		return (storage.has_value) ? std::move(storage.value) : throw std::invalid_argument("Attempted to access the value of an empty Optional");
	}

	const T& value() const && {
		return (storage.has_value) ? std::move(storage.value) : throw std::invalid_argument("Attempted to access the value of an empty Optional");
	}
	
	template<class U> T value_or(U&& u) const {
		return storage.has_value ? std::move(storage.value) : static_cast<T>(std::forward<U>(u));
	}

	template<class U> T value_or(U& u) const {
		return storage.has_value ? storage.value : static_cast<T>(std::forward<U>(u));
	}

	bool has_value() const {
		return storage.has_value;
	}

	Optional& operator=(const Optional& other) {
		if (this != &other) {
			if (other.storage.has_value) {
				if (!storage.has_value) {
					new(&storage.value) T(other.storage.value);
					storage.has_value = true;
				}
				else {
					storage.value = other.storage.value;
				}
			}
			else {
				reset();
			}
		}
		return *this;
	}

	Optional& operator=(Optional&& other) {
		if (this != &other) {
			if (other.storage.has_value) {
				if (!storage.has_value) {
					new(&storage.value) T(std::move(other.storage.value));
					storage.has_value = true;
				}
				else {
					storage.value = std::move(other.storage.value);
				}
			}
			else {
				reset();
			}
		}
		return *this;
	}

	Optional& operator= (const T& value) {
		if (storage.has_value) {
			storage.value = value;
		}
		else {
			new(&storage.value) T(value);
			storage.has_value = true;
		}
		return *this;
	}
	
	Optional& operator= (nullopt_t) noexcept {
		reset();
		return *this;
	}
	
	constexpr T& operator*() &  {
		return storage.value;
	}
	constexpr const T& operator*() const &  {
		return storage.value;
	}
	constexpr T&& operator*() && {
		return std::move(storage.value);
	}
	constexpr const T&& operator*() const && {
		return std::move(storage.value);
	}
	
	T* operator->() noexcept {
		return &storage.value;
	}
	
	explicit operator bool() const noexcept {
		return storage.has_value;
	}
};