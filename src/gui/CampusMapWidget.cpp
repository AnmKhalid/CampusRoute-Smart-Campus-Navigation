#include "gui/CampusMapWidget.h"
#include <QPainter>
#include <QPaintEvent>
#include <QFont>
#include <QPen>
#include <QBrush>
#include <algorithm>

CampusMapWidget::CampusMapWidget(QWidget* parent):QWidget(parent){setMinimumSize(560,420);setAutoFillBackground(true);}
void CampusMapWidget::setGraph(const campusroute::CampusGraph* graph){graph_=graph;update();}
void CampusMapWidget::setRoute(const std::vector<int>& route){route_=route;update();}

void CampusMapWidget::paintEvent(QPaintEvent*){
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(),QColor("#F5F8FC"));
    p.setPen(QColor("#DCE5EF"));
    for(int x=20;x<width();x+=30)p.drawLine(x,0,x,height());
    for(int y=20;y<height();y+=30)p.drawLine(0,y,width(),y);
    if(!graph_||graph_->locationCount()==0){p.setPen(QColor("#64748B"));p.drawText(rect(),Qt::AlignCenter,"Add campus locations to display the map.");return;}
    const auto locations=graph_->locations();
    double minX=locations.front().x,maxX=minX,minY=locations.front().y,maxY=minY;
    for(const auto& l:locations){minX=std::min(minX,l.x);maxX=std::max(maxX,l.x);minY=std::min(minY,l.y);maxY=std::max(maxY,l.y);}
    const double dx=std::max(1.0,maxX-minX),dy=std::max(1.0,maxY-minY);
    const double margin=65.0;const double sx=(width()-2*margin)/dx,sy=(height()-2*margin)/dy,scale=std::min(sx,sy);
    const double drawW=dx*scale,drawH=dy*scale,ox=(width()-drawW)/2,oy=(height()-drawH)/2;
    auto point=[&](const campusroute::Location& l){return QPointF(ox+(l.x-minX)*scale,oy+(l.y-minY)*scale);};
    auto find=[&](int id)->const campusroute::Location*{return graph_->findLocation(id);};
    // Base pathways
    graph_->forEachPath([&](const auto& a,const auto& b,double distance){Q_UNUSED(distance);p.setPen(QPen(QColor("#A8B6C8"),5,Qt::SolidLine,Qt::RoundCap));p.drawLine(point(a),point(b));});
    // Highlight the selected route
    if(route_.size()>1){p.setPen(QPen(QColor("#0D9488"),8,Qt::SolidLine,Qt::RoundCap));for(std::size_t i=1;i<route_.size();++i){const auto* a=find(route_[i-1]);const auto* b=find(route_[i]);if(a&&b)p.drawLine(point(*a),point(*b));}}
    // Draw nodes and labels
    for(const auto& l:locations){const QPointF c=point(l);const bool onRoute=std::find(route_.begin(),route_.end(),l.id)!=route_.end();
        p.setPen(QPen(Qt::white,2));p.setBrush(onRoute?QColor("#0D9488"):QColor("#2563EB"));p.drawEllipse(c,13,13);
        p.setPen(QColor("#1E293B"));QFont f=p.font();f.setPointSize(9);f.setBold(true);p.setFont(f);p.drawText(QRectF(c.x()-65,c.y()+17,130,32),Qt::AlignHCenter|Qt::AlignTop,QString::fromStdString(l.name));
    }
    p.setPen(QColor("#64748B"));p.drawText(QRect(12,10,width()-24,22),Qt::AlignLeft|Qt::AlignVCenter,"SCHEMATIC CAMPUS MAP  •  Distances are sample values, not surveyed coordinates");
}
