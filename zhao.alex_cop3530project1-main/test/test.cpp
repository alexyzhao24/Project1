#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include <functional>
#include <sstream>
#include <iostream>
#include <string>
#include "AVL.h"

using namespace std;

//helper
static string captureOutput(function<void()> fn) {
    ostringstream buf;
    streambuf* old = cout.rdbuf(buf.rdbuf());
    fn();
    cout.rdbuf(old);
    return buf.str();
}

TEST_CASE("Insert and find by ID", "[AVL]") {
    AVLTree tree;
    string out = captureOutput([&](){ tree.insert("\"Alice\"", "12345678"); });
    REQUIRE(out == "successful\n");
    out = captureOutput([&](){ tree.findID("12345678"); });
    REQUIRE(out == "Alice\n");
    out = captureOutput([&](){ tree.findID("87654321"); });
    REQUIRE(out == "unsuccessful\n");
}

TEST_CASE("Duplicate insert rejected", "[AVL]") {
    AVLTree tree;
    string out = captureOutput([&](){ tree.insert("\"Bob\"", "22222222"); });
    REQUIRE(out == "successful\n");
    out = captureOutput([&](){ tree.insert("\"Bob\"", "22222222"); });
    REQUIRE(out == "unsuccessful\n");
}

TEST_CASE("Traversals preserve order (inorder correctness)", "[AVL]") {
    AVLTree tree;
    tree.insert("\"Tom\"",   "20000000");
    tree.insert("\"Jerry\"", "10000000");
    tree.insert("\"Spike\"", "30000000");

    string out = captureOutput([&](){ tree.inOrderPrint(); });
    REQUIRE(out.find("Jerry") != string::npos);
    REQUIRE(out.find("Tom")   != string::npos);
    REQUIRE(out.find("Spike") != string::npos);
    REQUIRE(out.find("Jerry") < out.find("Tom"));
    REQUIRE(out.find("Tom")   < out.find("Spike"));
    string pre = captureOutput([&](){ tree.preOrderPrint(); });
    REQUIRE(pre.find("Tom") != string::npos);
}

TEST_CASE("Remove by ID works and reports correctly", "[AVL]") {
    AVLTree tree;
    tree.insert("\"Anna\"", "11111111");
    tree.insert("\"Bella\"", "22222222");
    tree.insert("\"Cara\"",  "33333333");
    string out = captureOutput([&](){ tree.removeID("22222222"); });
    REQUIRE(out == "successful\n");
    out = captureOutput([&](){ tree.findID("22222222"); });
    REQUIRE(out == "unsuccessful\n");
    out = captureOutput([&](){ tree.removeID("99999999"); });
    REQUIRE(out == "unsuccessful\n");
}

TEST_CASE("inOrderRemoval returns correct boolean and removes the correct node", "[AVL]") {
    AVLTree tree;
    tree.insert("\"Adam\"", "11111111");
    tree.insert("\"Ben\"",  "22222222");
    tree.insert("\"Carl\"", "33333333");
    bool removed = tree.inOrderRemoval(1);
    REQUIRE(removed == true);
    string out = captureOutput([&](){ tree.findID("22222222"); });
    REQUIRE(out == "unsuccessful\n");
    bool removed2 = tree.inOrderRemoval(100);
    REQUIRE(removed2 == false);
}