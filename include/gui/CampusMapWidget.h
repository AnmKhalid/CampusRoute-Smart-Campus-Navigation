#pragma once
#include "core/CampusGraph.h"
#include <QWidget>
#include <vector>

class CampusMapWidget : public QWidget {
    const campusroute::CampusGraph* graph_{};
    std::vector<int> route_;
public:
    explicit CampusMapWidget(QWidget* parent=nullptr);
    void setGraph(const campusroute::CampusGraph* graph);
    void setRoute(const std::vector<int>& route);
protected:
    void paintEvent(QPaintEvent* event) override;
};
