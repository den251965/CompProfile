#ifndef ReportStraightenedSlopes_H
#define ReportStraightenedSlopes_H

#include <QWidget>
#include <unordered_map>

#include "qcustomplot.h"
#include "../AxisCoord/waycoord.h"
#include "../FileData/dataprofile.h"
#include "../instrument.h"

//Ситуация на пути


class ReportStraightenedSlopes : public QObject
{
    Q_OBJECT
public:

    enum Type {
        Slopes = 0,
        Piket,
        metr50,
    };

    explicit ReportStraightenedSlopes(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, Type type = Slopes, QObject* parent = nullptr);

private slots:

    void setup_customplot();  //Инициализация и настройка кастомплот
    void load_profdata();//Отрисовка 0 графика это линия от начала и доконца графика
    const std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor> border_way_real();//Обрезка уклонов по границам
    void inclopesPoint(const Profile& item, std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor>& temp_set);
    const std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor> compute_rel_ukl();//Cуществующие уклоны отметки
    void load_ReportStraightenedSlopes(const std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor> &set_inf);//Отрисовка уклонов
    void set_border(double y_gr);//границы
    void set_border_graf();//все граница

private:

    QCustomPlot* customplot_ = nullptr;
    QCPGraph* Gr_object_ = nullptr;
    QCPGraph* Gr_delta_ = nullptr;
    QCPGraph* Gr_gr_ = nullptr;
    DataProfile* dataprofile_= nullptr;
    WayCoord* x_axis_ = nullptr;
    Type type_;

    //Примитивы
    std::vector<QCPItemText*> ukls_;
    std::vector<QCPItemText*> lens_;
    std::vector<QCPItemText*> prof_;
    double base_;
    static constexpr double base_y_slop = 16;

    std::unordered_map<uint64_t, SlopesPoint> fiks_;



};

#endif // ReportStraightenedSlopes_H
