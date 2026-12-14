#pragma once
#include <string>
#include <memory>

class GameFacade;

class Handler {
protected:
    std::shared_ptr<Handler> next_;
    GameFacade& facade_;

    static bool parseCoords(const std::string& token, int& x, int& y);
    static bool parseInt(const std::string& token, int& value);

public:
    explicit Handler(GameFacade& facade) : facade_(facade) {}
    virtual ~Handler() = default;

    std::shared_ptr<Handler> setNext(std::shared_ptr<Handler> next);
    virtual std::string handle(const std::string& cmd) = 0;
};

class HelpHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class CreateHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class MoveHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class AttackHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class CollectHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class HealHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class BuildHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class ResearchHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class ProduceHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class DistributeHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class StatsHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class SetLoggerHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class SetFormatHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class SaveHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class LoadHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};
