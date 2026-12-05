#pragma once
#include "models.h"
#include <vector>

// Выводит список абонентов и количество записей.
void showSubscribers(const std::vector<Subscriber>& subscribers);
// Добавляет абонента с уникальным телефоном и сохраняет данные.
void addSubscriber(std::vector<Subscriber>& subscribers);
// Заменяет поля выбранного абонента и сохраняет изменения.
void editSubscriber(std::vector<Subscriber>& subscribers);
// Удаляет выбранную запись после подтверждения.
void deleteSubscriber(std::vector<Subscriber>& subscribers);
// Ищет подстроку в фамилии, телефоне или тарифе.
void searchSubscribers(const std::vector<Subscriber>& subscribers);
// Сортирует пузырьком по фамилии, телефону или году подключения.
void sortSubscribers(std::vector<Subscriber>& subscribers);
// Выводит и подсчитывает абонентов, подключенных начиная с введенного года.
void countSubscribersByYear(const std::vector<Subscriber>& subscribers);
// administrator определяет доступность добавления, редактирования и удаления.
void runSubscriberMenu(std::vector<Subscriber>& subscribers, bool administrator);
