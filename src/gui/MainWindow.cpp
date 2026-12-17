#include "gui/MainWindow.h"
#include "dsa/SortAlgorithms.h"
#include "dsa/BinarySearchTree.h"
#include "dsa/CircularLinkedList.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QFile>
#include <QCoreApplication>
#include <QDir>
#include <QDateTime>
#include <QSplitter>
#include <QAbstractItemView>
#include <QTextBrowser>
#include <QDialog>
#include <QDialogButtonBox>
#include <QRegularExpression>
#include <algorithm>
#include <cmath>

using namespace campusroute;

namespace {
QPushButton* makeButton(const QString& text,const QString& color="#2563EB"){
    auto* b=new QPushButton(text);b->setCursor(Qt::PointingHandCursor);b->setStyleSheet(QString("QPushButton{background:%1;color:white;border:none;border-radius:8px;padding:9px 14px;font-weight:600;} QPushButton:hover{background:#1D4ED8;} QPushButton:disabled{background:#94A3B8;}").arg(color));return b;
}
void styleTable(QTableWidget* t){t->setAlternatingRowColors(true);t->setSelectionBehavior(QAbstractItemView::SelectRows);t->setEditTriggers(QAbstractItemView::NoEditTriggers);t->horizontalHeader()->setStretchLastSection(true);t->verticalHeader()->setVisible(false);}
QTableWidget* createTable(const QStringList& headers){auto* t=new QTableWidget(0,headers.size());t->setHorizontalHeaderLabels(headers);styleTable(t);return t;}
QString q(const std::string& s){return QString::fromStdString(s);}
}

MainWindow::MainWindow(QWidget* parent):QMainWindow(parent){
    setWindowTitle("CampusRoute | Smart Campus Navigation");resize(1280,820);
    dataDirectory_=QDir(QCoreApplication::applicationDirPath()).filePath("data");
    std::string error;
    if(!CampusRepository::load(dataDirectory_.toStdString(),graph_,error)){
        QMessageBox::warning(this,"Campus data",q(error)+"\nThe application will open with an empty map. Restore the sample data files in the data folder.");
    }
    const auto locs=graph_.locations();std::vector<int> shuttleIds;
    for(const auto& l:locs)if(l.category=="Transport"||l.category=="Facility"||l.category=="Academic")shuttleIds.push_back(l.id);
    if(shuttleIds.empty())for(const auto& l:locs)shuttleIds.push_back(l.id);
    shuttle_.setStops(shuttleIds);
    buildUi();refreshAll();
}

void MainWindow::buildUi(){
    auto* central=new QWidget;auto* root=new QVBoxLayout(central);root->setContentsMargins(18,16,18,16);root->setSpacing(12);
    auto* header=new QHBoxLayout;auto* title=new QLabel("CampusRoute");title->setStyleSheet("font-size:25px;font-weight:800;color:#172B4D;");auto* subtitle=new QLabel("SMART CAMPUS NAVIGATION & RESPONSE");subtitle->setStyleSheet("color:#64748B;font-size:10px;font-weight:700;letter-spacing:1px;");
    auto* headText=new QVBoxLayout;headText->addWidget(title);headText->addWidget(subtitle);header->addLayout(headText);header->addStretch();auto* status=new QLabel("●  Local campus data");status->setStyleSheet("color:#0F766E;font-weight:600;background:#CCFBF1;border-radius:10px;padding:8px 12px;");header->addWidget(status);root->addLayout(header);
    tabs_=new QTabWidget;tabs_->setDocumentMode(true);tabs_->addTab(buildNavigationTab(),"Navigation");tabs_->addTab(buildLocationsTab(),"Locations");tabs_->addTab(buildConnectionsTab(),"Pathways");tabs_->addTab(buildDirectoryTab(),"Directory");tabs_->addTab(buildEmergencyTab(),"Emergency");tabs_->addTab(buildShuttleTab(),"Shuttle");tabs_->addTab(buildHistoryTab(),"History");tabs_->addTab(buildAnalyticsTab(),"DSA Analytics");root->addWidget(tabs_);
    auto* footer=new QLabel("CampusRoute • C++17 + Qt Widgets • Educational DSA demonstration • Distances are illustrative sample data");footer->setStyleSheet("color:#64748B;font-size:10px;");root->addWidget(footer);
    setCentralWidget(central);setStyleSheet("QMainWindow{background:#F1F5F9;} QTabWidget::pane{border:1px solid #D9E2EC;border-radius:10px;background:white;} QTabBar::tab{padding:10px 16px;margin-right:3px;color:#475569;} QTabBar::tab:selected{background:white;color:#1D4ED8;border-bottom:3px solid #2563EB;font-weight:700;} QGroupBox{font-weight:700;border:1px solid #D9E2EC;border-radius:10px;margin-top:12px;padding:12px;background:white;} QGroupBox::title{subcontrol-origin:margin;left:12px;padding:0 5px;color:#334155;} QLineEdit,QComboBox,QSpinBox,QDoubleSpinBox{padding:8px;border:1px solid #CBD5E1;border-radius:6px;background:white;} QTableWidget{background:white;border:1px solid #E2E8F0;border-radius:8px;gridline-color:#E2E8F0;} QTextEdit{border:1px solid #CBD5E1;border-radius:8px;background:#F8FAFC;}");
}

QWidget* MainWindow::buildNavigationTab(){
    auto* w=new QWidget;auto* layout=new QVBoxLayout(w);auto* controls=new QGroupBox("Find a route");auto* form=new QHBoxLayout(controls);
    startCombo_=new QComboBox;endCombo_=new QComboBox;algorithmCombo_=new QComboBox;algorithmCombo_->addItems({"Dijkstra – shortest distance","BFS – fewest edges","DFS – depth-first route"});
    form->addWidget(new QLabel("From"));form->addWidget(startCombo_,1);form->addWidget(new QLabel("To"));form->addWidget(endCombo_,1);form->addWidget(new QLabel("Algorithm"));form->addWidget(algorithmCombo_,1);
    auto* find=makeButton("Find route");auto* undo=makeButton("Undo last route","#475569");form->addWidget(find);form->addWidget(undo);connect(find,&QPushButton::clicked,this,&MainWindow::findRoute);connect(undo,&QPushButton::clicked,this,&MainWindow::undoRoute);
    layout->addWidget(controls);
    auto* split=new QSplitter(Qt::Horizontal);map_=new CampusMapWidget;split->addWidget(map_);
    auto* side=new QWidget;auto* sideLayout=new QVBoxLayout(side);routeSummary_=new QLabel("Choose two campus locations and find a route.");routeSummary_->setWordWrap(true);routeSummary_->setStyleSheet("font-size:17px;font-weight:700;color:#172B4D;padding:10px;");routeDetails_=new QTextEdit;routeDetails_->setReadOnly(true);routeDetails_->setPlaceholderText("Route steps, visited vertices and algorithm details will appear here.");sideLayout->addWidget(routeSummary_);sideLayout->addWidget(routeDetails_);split->addWidget(side);split->setStretchFactor(0,3);split->setStretchFactor(1,2);layout->addWidget(split,1);return w;
}

QWidget* MainWindow::buildLocationsTab(){
    auto* w=new QWidget;auto* l=new QVBoxLayout(w);auto* row=new QHBoxLayout;auto* add=makeButton("+ Add location");auto* remove=makeButton("Delete selected","#DC2626");auto* save=makeButton("Save data","#0F766E");row->addWidget(add);row->addWidget(remove);row->addStretch();row->addWidget(save);l->addLayout(row);locationTable_=createTable({"ID","Location","Category","Map X","Map Y"});l->addWidget(locationTable_);connect(add,&QPushButton::clicked,this,&MainWindow::addLocation);connect(save,&QPushButton::clicked,this,&MainWindow::saveData);connect(remove,&QPushButton::clicked,this,[this]{auto row=locationTable_->currentRow();if(row<0)return;int id=locationTable_->item(row,0)->text().toInt();if(QMessageBox::question(this,"Delete location","Delete this location and its connected pathways?")==QMessageBox::Yes){graph_.removeLocation(id);refreshAll();}});return w;
}

QWidget* MainWindow::buildConnectionsTab(){
    auto* w=new QWidget;auto* l=new QVBoxLayout(w);auto* row=new QHBoxLayout;auto* add=makeButton("+ Add pathway");auto* remove=makeButton("Delete selected","#DC2626");auto* save=makeButton("Save data","#0F766E");row->addWidget(add);row->addWidget(remove);row->addStretch();row->addWidget(save);l->addLayout(row);pathTable_=createTable({"From ID","From location","To ID","To location","Distance (m)"});l->addWidget(pathTable_);connect(add,&QPushButton::clicked,this,&MainWindow::addPath);connect(save,&QPushButton::clicked,this,&MainWindow::saveData);connect(remove,&QPushButton::clicked,this,[this]{int r=pathTable_->currentRow();if(r<0)return;int a=pathTable_->item(r,0)->text().toInt(),b=pathTable_->item(r,2)->text().toInt();graph_.removePath(a,b);refreshAll();});return w;
}

QWidget* MainWindow::buildDirectoryTab(){
    auto* w=new QWidget;auto* l=new QVBoxLayout(w);auto* box=new QGroupBox("Search campus directory");auto* row=new QHBoxLayout(box);directorySearch_=new QLineEdit;directorySearch_->setPlaceholderText("Enter exact building name, e.g. Main Library");auto* search=makeButton("Search");row->addWidget(directorySearch_,1);row->addWidget(search);directoryResult_=new QLabel("The directory uses a custom hash table for exact-name lookup.");directoryResult_->setWordWrap(true);directoryResult_->setStyleSheet("font-size:15px;padding:20px;color:#334155;");l->addWidget(box);l->addWidget(directoryResult_);l->addStretch();connect(search,&QPushButton::clicked,this,&MainWindow::searchDirectory);connect(directorySearch_,&QLineEdit::returnPressed,this,&MainWindow::searchDirectory);return w;
}

QWidget* MainWindow::buildEmergencyTab(){
    auto* w=new QWidget;auto* l=new QVBoxLayout(w);auto* box=new QGroupBox("Create emergency request");auto* f=new QFormLayout(box);emergencyLocation_=new QComboBox;emergencySeverity_=new QComboBox;emergencySeverity_->addItem("Critical – 5",5);emergencySeverity_->addItem("High – 4",4);emergencySeverity_->addItem("Medium – 3",3);emergencySeverity_->addItem("Low – 2",2);emergencySeverity_->addItem("Routine – 1",1);emergencyDescription_=new QLineEdit;emergencyDescription_->setPlaceholderText("Describe the simulated emergency");f->addRow("Location",emergencyLocation_);f->addRow("Severity",emergencySeverity_);f->addRow("Description",emergencyDescription_);auto* add=makeButton("Add request");f->addRow(add);l->addWidget(box);auto* dispatch=makeButton("Dispatch highest-priority request","#0F766E");l->addWidget(dispatch);emergencyTable_=createTable({"Request ID","Location ID","Severity","Description","Priority order"});l->addWidget(emergencyTable_);connect(add,&QPushButton::clicked,this,&MainWindow::addEmergency);connect(dispatch,&QPushButton::clicked,this,&MainWindow::dispatchEmergency);return w;
}

QWidget* MainWindow::buildShuttleTab(){
    auto* w=new QWidget;auto* l=new QVBoxLayout(w);auto* intro=new QLabel("The campus shuttle follows a circular list of stops. When it reaches the final stop, the next operation returns to the first stop.");intro->setWordWrap(true);l->addWidget(intro);auto* next=makeButton("Move to next shuttle stop");shuttleCurrent_=new QLabel("Press the button to advance the shuttle.");shuttleCurrent_->setStyleSheet("font-size:20px;font-weight:700;padding:25px;color:#0F766E;");l->addWidget(next);l->addWidget(shuttleCurrent_);l->addStretch();connect(next,&QPushButton::clicked,this,&MainWindow::advanceShuttle);return w;
}

QWidget* MainWindow::buildHistoryTab(){auto* w=new QWidget;auto* l=new QVBoxLayout(w);historyTable_=createTable({"#","Navigation history"});l->addWidget(historyTable_);auto* note=new QLabel("History is maintained in a custom doubly linked list. Undo uses a custom linked stack.");note->setStyleSheet("color:#64748B;");l->addWidget(note);return w;}

QWidget* MainWindow::buildAnalyticsTab(){
    auto* w=new QWidget;auto* l=new QVBoxLayout(w);auto* title=new QLabel("Data Structures & Algorithm Observatory");title->setStyleSheet("font-size:20px;font-weight:800;color:#172B4D;");l->addWidget(title);auto* text=new QTextBrowser;text->setOpenExternalLinks(true);text->setHtml("<h3>Structures used by this application</h3><ul><li><b>Adjacency list:</b> custom singly linked lists store graph neighbours.</li><li><b>Linked queue:</b> BFS frontier (FIFO).</li><li><b>Recursion:</b> DFS traversal.</li><li><b>Binary min-heap:</b> Dijkstra frontier.</li><li><b>Binary search tree:</b> location index by numeric ID.</li><li><b>Hash table:</b> exact location-name lookup.</li><li><b>Binary search tree traversal / merge sort:</b> sorted location directory.</li><li><b>Priority heap:</b> emergency request dispatch (severity 5 first).</li><li><b>Circular linked list:</b> shuttle stop cycle.</li><li><b>Doubly linked list:</b> navigation history.</li><li><b>Linked stack:</b> undo last route.</li></ul><h3>Complexity notes</h3><table border='1' cellpadding='5' cellspacing='0'><tr><th>Algorithm / operation</th><th>Complexity</th></tr><tr><td>BFS / DFS adjacency list</td><td>O(V + E)</td></tr><tr><td>Dijkstra with binary heap</td><td>O((V + E) log V)</td></tr><tr><td>Hash lookup (average)</td><td>O(1), worst-case O(n)</td></tr><tr><td>BST lookup</td><td>Average O(log n), worst-case O(n)</td></tr><tr><td>Merge sort</td><td>O(n log n)</td></tr><tr><td>Queue enqueue / dequeue</td><td>O(1)</td></tr><tr><td>Heap insert / remove top</td><td>O(log n)</td></tr></table><p><i>These are theoretical complexity bounds. Actual performance depends on graph size, topology and implementation.</i></p>");l->addWidget(text);return w;
}

int MainWindow::selectedId(const QComboBox* combo)const{return combo?combo->currentData().toInt():-1;}
void MainWindow::refreshAll(){refreshLocationSelectors();refreshLocationTable();refreshPathTable();refreshEmergencyTable();refreshHistoryTable();map_->setGraph(&graph_);}
void MainWindow::refreshLocationSelectors(){const auto locs=graph_.locations();for(auto* c:{startCombo_,endCombo_,emergencyLocation_}){int old=c->currentData().toInt();c->clear();for(const auto& x:locs)c->addItem(q(x.name)+" (ID "+QString::number(x.id)+")",x.id);int i=c->findData(old);if(i>=0)c->setCurrentIndex(i);}}
void MainWindow::refreshLocationTable(){locationTable_->setRowCount(0);for(const auto& x:graph_.locations()){int r=locationTable_->rowCount();locationTable_->insertRow(r);QStringList v{QString::number(x.id),q(x.name),q(x.category),QString::number(x.x),QString::number(x.y)};for(int c=0;c<v.size();++c)locationTable_->setItem(r,c,new QTableWidgetItem(v[c]));}}
void MainWindow::refreshPathTable(){pathTable_->setRowCount(0);graph_.forEachPath([&](const Location& a,const Location& b,double d){int r=pathTable_->rowCount();pathTable_->insertRow(r);QStringList v{QString::number(a.id),q(a.name),QString::number(b.id),q(b.name),QString::number(d,'f',1)};for(int c=0;c<v.size();++c)pathTable_->setItem(r,c,new QTableWidgetItem(v[c]));});}
void MainWindow::refreshEmergencyTable(){emergencyTable_->setRowCount(0);int order=1;for(const auto& e:emergencies_.pending()){int r=emergencyTable_->rowCount();emergencyTable_->insertRow(r);QStringList v{QString::number(e.id),QString::number(e.locationId),QString::number(e.severity),q(e.description),QString::number(order++)};for(int c=0;c<v.size();++c)emergencyTable_->setItem(r,c,new QTableWidgetItem(v[c]));}}
void MainWindow::refreshHistoryTable(){historyTable_->setRowCount(0);auto values=routeHistory_.values();int n=1;for(const auto& s:values){int r=historyTable_->rowCount();historyTable_->insertRow(r);historyTable_->setItem(r,0,new QTableWidgetItem(QString::number(n++)));historyTable_->setItem(r,1,new QTableWidgetItem(s));}}

void MainWindow::findRoute(){const int start=selectedId(startCombo_),end=selectedId(endCombo_);if(start<=0||end<=0){QMessageBox::warning(this,"Route","Add at least two locations first.");return;}RouteResult r;const int method=algorithmCombo_->currentIndex();if(method==0)r=graph_.dijkstra(start,end);else if(method==1)r=graph_.breadthFirstSearch(start,end);else r=graph_.depthFirstSearch(start,end);map_->setRoute(r.locationIds);
    if(!r.found){routeSummary_->setText("No route found");routeDetails_->setPlainText(q(r.explanation));return;}
    QStringList names;for(int id:r.locationIds){auto* l=graph_.findLocation(id);names<< (l?q(l->name):QString("ID %1").arg(id));}
    routeSummary_->setText(QString("%1 route • %2 m • %3 visited") .arg(q(r.algorithm)).arg(r.distanceMeters,0,'f',1).arg(r.visitedCount));
    routeDetails_->setPlainText("Route:\n"+names.join("  →  ")+"\n\nDistance: "+QString::number(r.distanceMeters,'f',1)+" m\nVisited vertices: "+QString::number(r.visitedCount)+"\n\n"+q(r.explanation));
    routeUndo_.push(r.locationIds);routeHistory_.push_back(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")+" | "+q(r.algorithm)+" | "+names.join(" -> ")+" | "+QString::number(r.distanceMeters,'f',1)+" m");refreshHistoryTable();
}
void MainWindow::undoRoute(){std::vector<int> discarded,previous;if(!routeUndo_.pop(discarded)){QMessageBox::information(this,"Undo","There is no route to undo.");return;}if(routeUndo_.peek(previous)){map_->setRoute(previous);routeSummary_->setText("Previous route restored");}else{map_->setRoute({});routeSummary_->setText("Route cleared");} }

void MainWindow::addLocation(){
    QDialog dialog(this);dialog.setWindowTitle("Add campus location");auto* form=new QFormLayout(&dialog);QSpinBox id;id.setRange(1,999999);id.setValue(100);QLineEdit name,category;name.setPlaceholderText("e.g. Innovation Centre");category.setPlaceholderText("Academic, Library, Facility, Transport");QDoubleSpinBox x,y;x.setRange(0,1000);y.setRange(0,700);x.setValue(500);y.setValue(350);form->addRow("ID",&id);form->addRow("Name",&name);form->addRow("Category",&category);form->addRow("Map X",&x);form->addRow("Map Y",&y);QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);form->addRow(&buttons);connect(&buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);connect(&buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);if(dialog.exec()!=QDialog::Accepted)return;
    Location l{id.value(),name.text().trimmed().toStdString(),category.text().trimmed().toStdString(),x.value(),y.value()};if(!graph_.addLocation(l)){QMessageBox::warning(this,"Invalid location","Use a unique positive ID and unique non-empty name.");return;}refreshAll();
}
void MainWindow::addPath(){if(graph_.locationCount()<2){QMessageBox::warning(this,"Pathway","Add at least two locations first.");return;}auto locs=graph_.locations();QStringList labels;for(const auto& l:locs)labels<<QString::number(l.id)+" - "+q(l.name);bool ok=false;QString a=QInputDialog::getItem(this,"Add pathway","From",labels,0,false,&ok);if(!ok)return;QString b=QInputDialog::getItem(this,"Add pathway","To",labels,1,false,&ok);if(!ok)return;double d=QInputDialog::getDouble(this,"Pathway distance","Distance in metres",100.0,0.1,100000.0,1,&ok);if(!ok)return;int ai=a.section(" - ",0,0).toInt(),bi=b.section(" - ",0,0).toInt();if(!graph_.addPath(ai,bi,d,true)){QMessageBox::warning(this,"Pathway","Could not add pathway. Check that endpoints differ and this connection does not already exist.");return;}refreshAll();}
void MainWindow::searchDirectory(){const std::string name=directorySearch_->text().trimmed().toStdString();if(name.empty())return;auto* l=graph_.findLocationByName(name);if(!l){directoryResult_->setText("No exact name match found. Try the full building name.");return;}directoryResult_->setText(QString("<b>%1</b><br>ID: %2<br>Category: %3<br>Map position: (%4, %5)<br><br>Exact-name search uses a custom hash table.").arg(q(l->name)).arg(l->id).arg(q(l->category)).arg(l->x).arg(l->y));}
void MainWindow::addEmergency(){int location=selectedId(emergencyLocation_);if(location<=0){QMessageBox::warning(this,"Emergency","Add a location first.");return;}QString desc=emergencyDescription_->text().trimmed();if(desc.isEmpty()){QMessageBox::warning(this,"Emergency","Enter a short description.");return;}int id=emergencies_.addRequest(location,emergencySeverity_->currentData().toInt(),desc.toStdString());emergencyDescription_->clear();refreshEmergencyTable();QMessageBox::information(this,"Request created",QString("Emergency request #%1 added to the priority heap.").arg(id));}
void MainWindow::dispatchEmergency(){EmergencyRequest r;if(!emergencies_.dispatchNext(r)){QMessageBox::information(this,"Dispatch","No pending requests.");return;}auto* l=graph_.findLocation(r.locationId);QMessageBox::information(this,"Dispatch",QString("Dispatch request #%1\nSeverity: %2/5\nLocation: %3\nDetails: %4").arg(r.id).arg(r.severity).arg(l?q(l->name):QString::number(r.locationId)).arg(q(r.description)));refreshEmergencyTable();}
void MainWindow::advanceShuttle(){int id=-1;if(!shuttle_.nextStop(id)){shuttleCurrent_->setText("No shuttle stops configured.");return;}auto* l=graph_.findLocation(id);shuttleCurrent_->setText(QString("Next stop: %1 (ID %2)\nCircular linked list: after the last stop, it returns to the first.").arg(l?q(l->name):QString("Unknown")).arg(id));}
void MainWindow::saveData(){std::string error;if(!CampusRepository::save(dataDirectory_.toStdString(),graph_,error)){QMessageBox::critical(this,"Save failed",q(error));return;}QMessageBox::information(this,"Saved","Campus locations and pathways saved successfully.");}
