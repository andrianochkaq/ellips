#pragma once
#include "List.h"
#include "Ellipse.h"
#include <cassert>
#include <iostream>
#include "Exceptions.h"

List<Ellipse> filter(List<Ellipse>& list, double e_max);

void functional_test_split_ellipses() {

 
        // створення початкового списку
        List<Ellipse> list;

    list.push_back(Ellipse(Point(0, 0), 5, 3));
    list.push_back(Ellipse(Point(1, 1), 10, 8));
    list.push_back(Ellipse(Point(2, 2), 4, 1));

    // перевірка що елементи додались
    int count_before = 0;
    for (auto& e : list) {
        count_before++;
    }
    assert(count_before == 3);

    // сортування за спаданням площі
    list.sort([](const Ellipse& a, const Ellipse& b) {
        return a.area() > b.area();
        });

    // фільтрація за ексцентриситетом
    double limit = 0.8;
    List<Ellipse> filtered = filter(list, limit);

    // перевірка фільтрації
    int count_filtered = 0;

    for (auto& e : filtered) {
        assert(e.eccentricity() < limit);
        count_filtered++;
    }

    assert(count_filtered > 0);

    // перевірка видалення (remove)
    auto it = list.begin();
    list.remove(it);

    int count_after_remove = 0;
    for (auto& e : list) {
        count_after_remove++;
    }

    assert(count_after_remove == 2);

   cout << "Functional test passed!\n";


}
//filter()
//👉 додає нову поведінку без зміни List або Ellipse
