#pragma once

#include <qlist.h>
#include <qobject.h>
#include <qqmllist.h>
#include <qtypes.h>

template <typename T>
QQmlListProperty<T> readonlyQmlList(QObject *o, QList<T *> *list) {
  return QQmlListProperty<T>(
      o, list,
      [](QQmlListProperty<T> *p) {
        return static_cast<QList<T *> *>(p->data)->size();
      },
      [](QQmlListProperty<T> *p, qsizetype idx) {
        return static_cast<QList<T *> *>(p->data)->at(idx);
      });
}

template <typename T> struct QmlListHelper {
  static T *list_at(QQmlListProperty<T> *prop, qsizetype idx) {
    return static_cast<QList<T *> *>(prop->data)->at(idx);
  }

  static qsizetype list_count(QQmlListProperty<T> *prop) {
    return static_cast<QList<T *> *>(prop->data)->size();
  }

  static QQmlListProperty<T> readonly_list(QObject *self, QList<T *> *list) {
    return QQmlListProperty<T>(self, list, &QmlListHelper<T>::list_count,
                               &QmlListHelper<T>::list_at);
  }
};
