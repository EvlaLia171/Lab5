#include "CommandHandler.h"
#include "Command.h"
#include <sstream>
#include <vector>

namespace {
std::vector<std::string> splitTokens(const std::string& str) {
    std::istringstream iss(str);
    std::vector<std::string> tokens;
    std::string tok;
    while (iss >> tok) tokens.push_back(tok);
    return tokens;
}
}

std::shared_ptr<Handler> Handler::setNext(std::shared_ptr<Handler> next) {
    next_ = std::move(next);
    return next_;
}

bool Handler::parseInt(const std::string& token, int& value) {
    try {
        size_t pos = 0;
        value = std::stoi(token, &pos);
        return pos == token.size();
    } catch (...) {
        return false;
    }
}

bool Handler::parseCoords(const std::string& token, int& x, int& y) {
    auto comma = token.find(',');
    if (comma == std::string::npos) return false;
    return parseInt(token.substr(0, comma), x) && parseInt(token.substr(comma + 1), y);
}

std::string HelpHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "help") {
        return "Доступные команды:\n"
               "  create unit <infantry|archer|mage|flying> at <x>,<y>\n"
               "  move unit <id> to <x>,<y>\n"
               "  attack unit <attacker_id> target <target_id>\n"
               "  collect unit <unit_id> from <building_id>\n"
               "  heal unit <mage_id> target <target_id>\n"
               "  build <barracks|mine|hospital> at <x>,<y>\n"
               "  research <attack_upgrade|armor_upgrade>\n"
               "  produce <unit_type> in <building_id>\n"
               "  distribute <resource_type> to <building_id> <amount>\n"
               "  stats [units|buildings|resources]\n"
               "  set_logger <console|file <имя_файла>|null>\n"
               "  set_format <text|json|csv>\n"
               "  save <имя_файла>\n"
               "  load <имя_файла>\n"
               "  exit";
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда. Введите 'help'.";
}

std::string CreateHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (t.size() >= 2 && t[0] == "create" && t[1] == "unit") {
        int x, y;
        if (t.size() != 5 || t[3] != "at" || !parseCoords(t[4], x, y)) {
            return "[Ошибка синтаксиса] Ожидается: create unit <type> at <x>,<y>";
        }
        CreateUnitCommand command(facade_, t[2], x, y);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string MoveHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (t.size() >= 2 && t[0] == "move" && t[1] == "unit") {
        int id, x, y;
        if (t.size() != 5 || !parseInt(t[2], id) || t[3] != "to" || !parseCoords(t[4], x, y)) {
            return "[Ошибка синтаксиса] Ожидается: move unit <id> to <x>,<y>";
        }
        MoveUnitCommand command(facade_, id, x, y);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string AttackHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (t.size() >= 2 && t[0] == "attack" && t[1] == "unit") {
        int attackerId, targetId;
        if (t.size() != 5 || !parseInt(t[2], attackerId) || t[3] != "target" || !parseInt(t[4], targetId)) {
            return "[Ошибка синтаксиса] Ожидается: attack unit <id> target <id>";
        }
        AttackCommand command(facade_, attackerId, targetId);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string CollectHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (t.size() >= 2 && t[0] == "collect" && t[1] == "unit") {
        int unitId, buildingId;
        if (t.size() != 5 || !parseInt(t[2], unitId) || t[3] != "from" || !parseInt(t[4], buildingId)) {
            return "[Ошибка синтаксиса] Ожидается: collect unit <id> from <building_id>";
        }
        CollectResourceCommand command(facade_, unitId, buildingId);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string HealHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (t.size() >= 2 && t[0] == "heal" && t[1] == "unit") {
        int healerId, targetId;
        if (t.size() != 5 || !parseInt(t[2], healerId) || t[3] != "target" || !parseInt(t[4], targetId)) {
            return "[Ошибка синтаксиса] Ожидается: heal unit <id> target <id>";
        }
        HealCommand command(facade_, healerId, targetId);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string BuildHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "build") {
        int x, y;
        if (t.size() != 4 || t[2] != "at" || !parseCoords(t[3], x, y)) {
            return "[Ошибка синтаксиса] Ожидается: build <building_type> at <x>,<y>";
        }
        BuildBuildingCommand command(facade_, t[1], x, y);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string ResearchHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "research") {
        if (t.size() != 2) {
            return "[Ошибка синтаксиса] Ожидается: research <upgrade_name>";
        }
        ResearchCommand command(facade_, t[1]);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string ProduceHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "produce") {
        int buildingId;
        if (t.size() != 4 || t[2] != "in" || !parseInt(t[3], buildingId)) {
            return "[Ошибка синтаксиса] Ожидается: produce <unit_type> in <building_id>";
        }
        ProduceUnitCommand command(facade_, t[1], buildingId);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string DistributeHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "distribute") {
        int buildingId, amount;
        if (t.size() != 5 || t[2] != "to" || !parseInt(t[3], buildingId) || !parseInt(t[4], amount)) {
            return "[Ошибка синтаксиса] Ожидается: distribute <resource_type> to <building_id> <amount>";
        }
        DistributeResourcesCommand command(facade_, t[1], buildingId, amount);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string StatsHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "stats") {
        if (t.size() == 1) {
            StatsCommand command(facade_, "all");
            return command.execute();
        }
        if (t.size() == 2 && (t[1] == "units" || t[1] == "buildings" || t[1] == "resources")) {
            StatsCommand command(facade_, t[1]);
            return command.execute();
        }
        return "[Ошибка синтаксиса] Ожидается: stats [units|buildings|resources]";
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string SetLoggerHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "set_logger") {
        if (t.size() == 2 && (t[1] == "console" || t[1] == "null")) {
            SetLoggerCommand command(facade_, t[1]);
            return command.execute();
        }
        if (t.size() == 3 && t[1] == "file") {
            SetLoggerCommand command(facade_, "file", t[2]);
            return command.execute();
        }
        return "[Ошибка синтаксиса] Ожидается: set_logger <console|file <имя_файла>|null>";
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string SetFormatHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "set_format") {
        if (t.size() == 2 && (t[1] == "text" || t[1] == "json" || t[1] == "csv")) {
            SetFormatCommand command(facade_, t[1]);
            return command.execute();
        }
        return "[Ошибка синтаксиса] Ожидается: set_format <text|json|csv>";
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string SaveHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "save") {
        if (t.size() != 2) {
            return "[Ошибка синтаксиса] Ожидается: save <имя_файла>";
        }
        SaveCommand command(facade_, t[1]);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда.";
}

std::string LoadHandler::handle(const std::string& cmd) {
    auto t = splitTokens(cmd);
    if (!t.empty() && t[0] == "load") {
        if (t.size() != 2) {
            return "[Ошибка синтаксиса] Ожидается: load <имя_файла>";
        }
        LoadCommand command(facade_, t[1]);
        return command.execute();
    }
    return next_ ? next_->handle(cmd) : "[Ошибка] Неизвестная команда. Введите 'help' для списка команд.";
}
