#ifndef FORM_H
#define FORM_H

#include <QWidget>
//#include <QOpenGLWidget>
//#include <QOpenGLContext>

#include "qcustomplot.h"
#include "../../TableFilemodel/tablemod.h"
#include "../data_apr.h"
#include "MarkingUpObject/object_processing.h"
#include "MarkingPlanWay/stasionway.h"
#include "MarkingUpCurves/curves_processing.h"
//#include "MarkingUpUroven/uroven_processing.h"
#include "MarkingUpProfile/profile_processing.h"
#include "CompStraightenedSlopes/straightenedslopes.h"
#include "CompDeltaInflectionPoints/deltainflectionpoints.h"
#include "ReportOjectProfile/object_profile.h"
#include "ReportPlanWay/reportstasionway.h"
#include "ReportPlan/reportplan.h"
#include "ReportKilometr/reportkilometr.h"
#include "ReportStraightenedSlopes/reportstraightenedslopes.h"
#include "FileData/dataprofile.h"
#include "AxisCoord/waycoord.h"
#include "Scaled/keymovescaled.h"

namespace Ui {
class Form;
}

class Form : public QWidget
{
    Q_OBJECT

public:

    enum TYPE_GRAF {
        OBJECT = 0,
        CURVES,
        PROFIL,
        REZULT,
    };

    explicit Form(TYPE_GRAF type, BDConnector* apriorBD, const DataFiles* current_file, QWidget *parent = nullptr);
    ~Form();

    void Settings();    

protected:

   void keyPressEvent(QKeyEvent *event) override;

signals:

   void BeginENDModel(int km, int m, int km_1, int m_1);// обновление границ в моделе и темпфиле прокидка

private slots:

    void SetupAxis();
    void SetupGraf();
    void updating_piketaje(uint64_t id, int km, int m);
    void Clearing_graf(QCustomPlot* customplot);

private:

    Ui::Form *ui;
    TYPE_GRAF type_;

    std::unique_ptr<DATA_APR> data_apr_;

    const DataFiles* current_file_ = nullptr;
    std::unique_ptr<DataProfile> dataprofile_;

    std::unique_ptr<KeyMoveScaled> scaled_; //логика зумирования по клавиатуре
    std::unique_ptr<WayCoord> x_axis_;// путевая координата на графике
    ObjectProcessing* obj_ = nullptr;
    CurvesProcessing* curv_ = nullptr;//Разметка кривых
    CurvesProcessing* urov_ = nullptr;//Разметка уровня
    StasionWay* planobj_ = nullptr;
    ProfileMrkProcessing* profmark_ = nullptr;
    StraightenedSlopes* slop_ = nullptr;
    DeltaInflectionPoints *dlinf_ = nullptr;
    ReportObjectProfile* rep_prf_ = nullptr;
    ReportStasionWay* rep_way_ = nullptr;
    ReportStraightenedSlopes* rep_slp_ = nullptr;
    ReportStraightenedSlopes* rep_slp_such_ = nullptr;
    ReportPlan* rep_pln_ = nullptr;
    ReportKilometr* rep_km_ = nullptr;

};

#endif // FORM_H
