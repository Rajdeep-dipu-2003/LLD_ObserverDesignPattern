#include<iostream>
#include<vector>
#include<string> 
#include<algorithm>

using namespace std;

class ISubscriber {
public:
    virtual void update() = 0;
    virtual ~ISubscriber() {}
};

class IChannel {
public:
    virtual void subscribe(ISubscriber* sb) = 0;
    virtual void unsubscribe(ISubscriber *sb) = 0;
    virtual void notifySubscribers() = 0;
    virtual ~IChannel() {}
};

class Channel: public IChannel {
private:
    vector<ISubscriber*> subscribers;
    string name;
    string latestVideo;
public:
    Channel(const string &name) {
        this -> name = name;
    }

    void subscribe(ISubscriber* sb) override {
        if (find(subscribers.begin(), subscribers.end(), sb) == subscribers.end()) {
            subscribers.push_back(sb);
        }
    }

    void unsubscribe(ISubscriber* sb) override {
        auto it = find(subscribers.begin(), subscribers.end(), sb);
        if (it != subscribers.end()) {
            subscribers.erase(it);
        }
    }

    void notifySubscribers() override {
        for (auto &sub : subscribers) {
            sub->update();
        }
    }

    void uploadVideo(const string &title) {
        latestVideo = title;
        cout << "Latest video uploaded: " + latestVideo + "\n";
        notifySubscribers();
    }

    string getVideoData() {
        return "\nCheckout our new Video : " + latestVideo + "\n";
    }
};

class Subscriber : public ISubscriber {
private:
    string name;
    Channel* channel;
public:
    Subscriber(const string &name, Channel* channel) {
        this -> name = name;
        this -> channel = channel;
    }

    void update() override {
        cout << this -> channel -> getVideoData();
    }
};

int main () {
    Channel *channel = new Channel("SD");

    Subscriber *sub1 = new Subscriber("Raj", channel);
    Subscriber *sub2 = new Subscriber("Deep", channel);

    channel -> subscribe(sub1);
    channel -> subscribe(sub2);

    // Upload a video: both Raj and Deep are notified
    channel->uploadVideo("Observer Pattern Tutorial");

    // Raj unsubscribes; Deep remains subscribed
    channel->unsubscribe(sub1);

    // Upload another video: only Deep is notified
    channel->uploadVideo("Decorator Pattern Tutorial");
}