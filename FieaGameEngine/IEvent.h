#pragma once
#include "RTTI.h"
#include "GameClock.h"
#include <vector>
#include "Subscriber.h"

namespace Fiea::GameEngine
{
    class EventManager;
    class IEvent : public RTTI
    {
        RTTI_DECLARATIONS(IEvent, RTTI);

        friend EventManager;

    public:
        IEvent() = delete;
        IEvent(const IEvent& rhs) = default;
        IEvent& operator=(const IEvent& rhs) = default;
        IEvent(IEvent&& rhs) = default;
        IEvent& operator=(IEvent&& rhs) = default;
        virtual ~IEvent();

        GameTime::Millis TimeEnqueued();
        GameTime::Millis Delay();
        bool IsExpired(const GameTime& currentTime);
        virtual void Deliver(const GameTime& gameTime) const;
        bool DeleteAfterPublishing();

        void AddSubscriber(Subscribers& sub);
        void RemoveSubscriber(Subscribers& sub);
        void emptySubscribers();
        void SetEnqueueAndDelay(const GameTime& currentTime, const GameTime::Millis delayTime);

    private:
        GameTime::Millis enqueueTime = 0;
        GameTime::Millis delay = 0;
        bool delivered = false;
        bool deleteAfterPublishing = true;

        void SetEnqueueTime(const GameTime& currentTime);

    protected:
        std::vector<Subscribers*> subcribers;
    };
}