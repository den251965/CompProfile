#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <QPixmap>
#include <unordered_map>

class Instrument
{
public:

    Instrument() = default;

    static QPixmap setSVGRender(const QString& svg);// Рендеринг SVG
    static QPointF setPointGraF(double key, double value);//единый метод расчета координат точки на графике профиля, его разметки
    static QPixmap Videlenie(const QPixmap &t, QColor gh);//Изменение цвета картинки при выделении
    static QPixmap povort(const QPixmap& px, int angle);//Поворот картинки

    //Поиск
    template <typename Container>
    static const typename Container::mapped_type* ConstFindMap(const Container& container, const typename Container::key_type& key)
    {
        auto it = container.find(key);
        return it != container.cend() ? &it->second : nullptr;
    }

    template <typename Container>
    static typename Container::mapped_type* FindMap(Container& container, const typename Container::key_type& key)
    {
        auto it = container.find(key);
        return it != container.cend() ? &it->second : nullptr;
    }

    constexpr static int32_t angle = 270;// Угол поворота
};

#endif // INSTRUMENT_H
