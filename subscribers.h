#pragma once
#include "models.h"
#include <vector>

void showSubscribers(const std::vector<Subscriber>& subscribers);
void addSubscriber(std::vector<Subscriber>& subscribers);
void editSubscriber(std::vector<Subscriber>& subscribers);
void deleteSubscriber(std::vector<Subscriber>& subscribers);
void searchSubscribers(const std::vector<Subscriber>& subscribers);
void sortSubscribers(std::vector<Subscriber>& subscribers);
void countSubscribersByYear(const std::vector<Subscriber>& subscribers);
void runSubscriberMenu(std::vector<Subscriber>& subscribers, bool administrator);
