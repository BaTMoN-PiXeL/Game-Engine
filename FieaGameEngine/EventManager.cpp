#include "pch.h"
#include "EventManager.h"

namespace Fiea::GameEngine
{
	/**
	* @brief Enqueues an event with a specified delay.
	*
	* This function adds an event to the event queue to be processed after a certain delay.
	*
	* @param event Pointer to the event to be enqueued.
	* @param currentTime Reference to the current game time.
	* @param delayTime Delay time until the event should be processed, in milliseconds.
	*/
	void EventManager::Enqueue(IEvent* event, const GameTime& currentTime, const GameTime::Millis delayTime)
	{
		event->SetEnqueueAndDelay(currentTime, delayTime);

		if (mEvent == nullptr)
		{
			mEvent = new std::vector<IEvent*>();
		}
		mEvent->push_back(event);
	}

	/**
	* @brief Updates the event manager and processes queued events.
	*
	* This function iterates through the event queue, checks for expired events, delivers
	* them if they are expired, and removes them from the queue if necessary.
	*
	* @param gameTime The current game time.
	*/
	void EventManager::Update(const GameTime& gameTime)
	{
		for (auto it = mEvent->begin(); it != mEvent->end();)
		{
			if ((*it)->IsExpired(gameTime))
			{
				(*it)->Deliver(gameTime);

				if ((*it)->DeleteAfterPublishing())
				{
					delete* it;
					it = mEvent->erase(it);
					continue;
				}
			}
			++it;
		}
	}

	/**
	* @brief Adds subscribers for a specific event ID.
	*
	* If the subscriber list for the given event ID does not exist, it creates a new one.
	*	
	* @param id The ID of the event.
	* @param s The reference to the subscribers to be added.
	*/
	void EventManager::AddSubscribers(size_t id, Subscribers& subscriber)
	{
		if (mSubscribers == nullptr)
		{
			mSubscribers = new std::unordered_map<size_t, std::vector<Subscribers*>>();
		}

		auto inserted = mSubscribers->emplace(id, std::vector<Subscribers*>());

		inserted.first->second.push_back(&subscriber);
	}

	/**
	* @brief Removes subscribers for a specific event ID.
	*
	* @param id The ID of the event.
	* @param s The reference to the subscribers to be removed.
	*/
	void EventManager::RemoveSubscribers(size_t id, Subscribers& subscriber)
	{
		if (mSubscribers != nullptr)
		{
			auto it = mSubscribers->find(id);
			if (it != mSubscribers->end())
			{
				auto& subscribers = it->second;
				for (auto iter = subscribers.begin(); iter != subscribers.end(); ++iter)
				{
					if (*iter == &subscriber)
					{
						subscribers.erase(iter);
						break;
					}
				}
			}
		}
	}

	/**
	* @brief Removes a subscriber from all events.
	*
	* @param s Pointer to the subscriber to be removed.
	*/
	void EventManager::RemoveSubscriberFromAllEvents(Subscribers* subscriber)
	{
		if (subscriber == nullptr)
			return;

		for (auto& subscriberEntry : *mSubscribers)
		{
			if (subscriberEntry.second.empty())
			{
				continue;
			}
			else
			{
				auto it = std::find(subscriberEntry.second.begin(), subscriberEntry.second.end(), subscriber);
				if (it != subscriberEntry.second.end())
				{
					subscriberEntry.second.erase(it);
				}
			}
		}

	}

	/**
	* @brief Gets the total count of all subscribers across all events.
	*
	* @return The total count of subscribers.
	*/
	size_t EventManager::GetAllSubs()
	{
		if (mSubscribers != nullptr)
		{
			size_t count = 0;
			for (auto& vec : *mSubscribers)
			{
				count += vec.second.size();
			}
			return count;
		}
		else
		{
			return 0;
		}

	}

	/**
	* @brief Cleans up the event manager by deleting all events and subscribers.
	*/
	void EventManager::Cleanup()
	{
		if (mEvent != nullptr)
		{
			for (auto ev : *mEvent)
			{
				delete ev;
			}
			mEvent->clear();
			delete mEvent;
			mEvent = nullptr;
		}

		if (mEvent != nullptr)
		{
			RemoveAllSubs();
			delete mSubscribers;
			mSubscribers = nullptr;
		}
	}

	/**
	* @brief Clears all events.
	*/
	void EventManager::Clear()
	{
		for (auto event : *mEvent)
		{
			delete event;
		}
		mEvent->clear();
	}

	/**
	* @brief Removes all subscribers.
	*/
	void EventManager::RemoveAllSubs()
	{
		if (mSubscribers != nullptr)
		{
			mSubscribers->clear();
		}

	}

	/**
	* @brief Gets the size of the event queue.
	*
	* @return The size of the event queue.
	*/
	size_t EventManager::Size()
	{
		if (mEvent)
		{
			return mEvent->size();
		}
		return size_t(0);
	}

	/**
	* @brief Checks if the event queue is empty.
	*
	* @return True if the event queue is empty, false otherwise.
	*/
	bool EventManager::IsEmpty()
	{
		if (mEvent)
		{
			return mEvent->empty();
		}
		return true;

	}
}