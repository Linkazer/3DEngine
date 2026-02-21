#pragma once
#include <functional>
#include <vector>
#include <cstddef>

struct DelegateHandle
{
	std::size_t id;
};

template<typename ReturnType, typename... Args>
class Delegate
{
public :

	DelegateHandle operator+=(const std::function<ReturnType(Args&&...)>& func)
	{
		DelegateHandle toReturn;
		toReturn.id = ++nextId;

		callbacks.push_back({ toReturn.id, std::move(func) });

		return toReturn;
	}

	void operator-=(const DelegateHandle& handle)
	{
		std::erase_if(callbacks, [&](auto& c) {return c.first == handle.id; });
	}

	ReturnType Invoke(Args&&... args)
	{
		for (auto& [id, func] : callbacks)
		{
			func(std::forward<Args>(args)...);
		}
	}

private :
	std::vector<std::pair<std::size_t, std::function<ReturnType(Args&&...)>>> callbacks;
	std::size_t nextId;
};

