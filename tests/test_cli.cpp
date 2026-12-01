#include <catch2/catch_test_macros.hpp>
#include "cli.hpp"
#include <vector>
#include <string>

// Helper for parsing argv
CliOptions call_parser(std::vector<std::string> args) {
    std::vector<char*> argv;
    for(auto& s :args) {
        argv.push_back(s.data());
    }
    return parse_args(static_cast<int>(argv.size()),argv.data());
}

// Blank input or no input arguments
TEST_CASE("Blank input", "[help]") {
    auto result = call_parser({"organiser"});
    REQUIRE(result.command == Command::Help);
}

// Invalid arguments
TEST_CASE("Invalid input", "[help]") {
    auto result = call_parser({"organiser", "foobar"});
    REQUIRE(result.command == Command::Invalid);
}

// Help
TEST_CASE("Help Verbose", "[help]") {
    auto result = call_parser({"organiser", "--help"});
    REQUIRE(result.command == Command::Help);
}


TEST_CASE("Help shorthand", "[help]") {
    auto result = call_parser({"organiser", "-h"});
    REQUIRE(result.command == Command::Help);
}

// Run and dry-run with invalid input
TEST_CASE("Run", "[run]") {
    auto result = call_parser({"organiser", "run"});
    REQUIRE(result.command == Command::Run);
    REQUIRE(result.dry_run == false);
}

TEST_CASE("Run Invalid", "[run]") {
    auto result = call_parser({"organiser", "run", "--dyr-run"});
    REQUIRE(result.command == Command::Invalid);
    REQUIRE(result.dry_run == false);
}

TEST_CASE("Dry Run", "[run]") {
    auto result = call_parser({"organiser", "run", "--dry-run"});
    REQUIRE(result.command == Command::Run);
    REQUIRE(result.dry_run == true);
}

// Search 
TEST_CASE("Search black argument", "[search]") {
    auto result = call_parser({"organiser", "search"});
    REQUIRE(result.command == Command::Invalid);
    REQUIRE(result.error_message == "search requires a query");
}

TEST_CASE("Search", "[search]") {
    auto result = call_parser({"organiser", "search", "invoice"});
    REQUIRE(result.command == Command::Search);
    REQUIRE(result.query == "invoice");
}

//Recent
TEST_CASE("Recent default", "[recent]") {
    auto result = call_parser({"organiser", "recent"});
    REQUIRE(result.command == Command::Recent);
    REQUIRE(result.recent_limit == 10);
}

TEST_CASE("Recent limit", "[recent]") {
    auto result = call_parser({"organiser", "recent", "15"});
    REQUIRE(result.command == Command::Recent);
    REQUIRE(result.recent_limit == 15);
}

TEST_CASE("Recent negative limit", "[recent]") {
    auto result = call_parser({"organiser", "recent", "-1"});
    REQUIRE(result.command == Command::Invalid);
}

TEST_CASE("Recent invalid", "[recent]") {
    auto result = call_parser({"organiser", "recent", "abc"});
    REQUIRE(result.command == Command::Invalid);

}

//Undo
TEST_CASE("Undo last batch", "[Undo]") {
    auto result = call_parser({"organiser", "undo", "--last-batch"});
    REQUIRE(result.command == Command::Undo);
    REQUIRE(result.undo_last_batch == true);
}

TEST_CASE("Undo Invalid", "[Undo]") {
    auto result = call_parser({"organiser", "undo"});
    REQUIRE(result.command == Command::Invalid);
    REQUIRE(result.undo_last_batch == false);
}


TEST_CASE("Undo valid id", "[Undo]") {
    auto result = call_parser({"organiser", "undo", "42"});
    REQUIRE(result.command == Command::Undo);
    REQUIRE(result.undo_last_batch == false);
    REQUIRE(result.undo_move_id == 42);
}

TEST_CASE("Undo negative id", "[Undo]") {
    auto result = call_parser({"organiser", "undo", "-1"});
    REQUIRE(result.command == Command::Invalid);
    REQUIRE(result.undo_last_batch == false);
}


TEST_CASE("Undo non number", "[Undo]") {
    auto result = call_parser({"organiser", "undo", "abc"});
    REQUIRE(result.command == Command::Invalid);
    REQUIRE(result.undo_last_batch == false);
}


