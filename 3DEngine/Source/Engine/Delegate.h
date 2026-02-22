#pragma once
#include <functional>
#include <vector>
#include <cstddef>

struct DelegateHandle
{
	std::size_t id;
};

template<typename... Args>
class Delegate
{
public :
	using Callback = std::function<void(Args...)>;

	DelegateHandle AddCallback(Callback callback)
	{
		DelegateHandle handle;
		handle.id = ++nextId;

		callbacks.push_back({ handle.id, callback });

		return handle;
	}

	void RemoveCallback(DelegateHandle handle)
	{
		std::erase_if(callbacks, [&](auto& c) {return c.first == handle.id; });
	}

	void Invoke(Args... args)
	{
		for (auto& [id, func] : callbacks)
		{
			func(std::forward<Args>(args)...);
		}
	}

private :
	std::vector<std::pair<std::size_t, std::function<void(Args...)>>> callbacks;
	std::size_t nextId;
};

