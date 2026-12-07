#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Table.H>
#include <FL/fl_draw.H>
#include <FL/Fl_Window.H>
#include <dirent.h>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
struct Drive { std::string name, model, size, transport; };
static std::string read_sysfs(const std::string& p) { std::ifstream f(p); std::string s; std::getline(f,s); return s; }
static std::vector<Drive> discover() {
 std::vector<Drive> out; DIR* d=opendir("/sys/block"); if(!d) return out;
 while(dirent* e=readdir(d)) { std::string n=e->d_name;
  if(n=="."||n==".."||n.rfind("loop",0)==0||n.rfind("ram",0)==0||n.rfind("zram",0)==0) continue;
  std::string b="/sys/block/"+n, sec=read_sysfs(b+"/size"); if(sec.empty()) continue;
  unsigned long long bytes=0; try{bytes=std::stoull(sec)*512ULL;}catch(...){continue;}
  std::ostringstream sz; sz<<bytes/(1000ULL*1000ULL*1000ULL)<<" GB";
  std::string model=read_sysfs(b+"/device/model"), vendor=read_sysfs(b+"/device/vendor");
  if(model.empty()) model=read_sysfs(b+"/device/name"); if(model.empty()) model="Unknown device";
  if(!vendor.empty()) model=vendor+" "+model;
  std::string tr=read_sysfs(b+"/device/transport"); if(tr.empty()) tr="Unknown";
  out.push_back({n,model,sz.str(),tr});
 }
 closedir(d); std::sort(out.begin(),out.end(),[](const Drive&a,const Drive&b){return a.name<b.name;}); return out;
}
class DriveTable: public Fl_Table {
 std::vector<Drive> drives;
public:
 DriveTable(int x,int y,int w,int h):Fl_Table(x,y,w,h){end();}
 void refresh(){drives=discover(); rows((int)drives.size()+1); redraw();}
 void draw_cell(TableContext c,int R,int C,int X,int Y,int W,int H) override {
  if(c==COL_HEADER){fl_push_clip(X,Y,W,H);fl_color(0x26364a00);fl_rectf(X,Y,W,H);fl_color(0xe5edf5ff);const char*t[]={"Device","Model","Capacity","Transport"};fl_draw(t[C],X+8,Y+H/2+5);fl_pop_clip();}
  else if(c==CELL){fl_push_clip(X,Y,W,H);fl_color(0x17233400);fl_rectf(X,Y,W,H);fl_color(0x34445a00);fl_rect(X,Y,W,H);fl_color(0xe5edf5ff);std::string s;
   if(R<(int)drives.size()){const Drive&d=drives[R];s=C==0?"/dev/"+d.name:C==1?d.model:C==2?d.size:d.transport;}
   fl_draw(s.c_str(),X+8,Y+H/2+5);fl_pop_clip();}
 }
};
int main(){
 Fl::scheme("gtk+"); Fl_Window win(1180,720,"ShredOS Enterprise | Data Sanitization"); win.color(0x101a29ff);
 Fl_Box header(24,18,1132,54,"SHREDOS  /  ENTERPRISE DATA SANITIZATION"); header.labelsize(22);header.labelfont(FL_BOLD);header.labelcolor(0xeaf2ffff);header.align(FL_ALIGN_LEFT|FL_ALIGN_INSIDE);
 Fl_Box sub(24,82,1132,34,"Storage inventory  -  Read-only discovery mode");sub.labelsize(15);sub.labelcolor(0x9eb2caff);sub.align(FL_ALIGN_LEFT|FL_ALIGN_INSIDE);
 DriveTable table(24,140,1132,460);table.cols(4);table.col_width(0,150);table.col_width(1,560);table.col_width(2,180);table.col_width(3,180);table.col_header(1);table.row_header(0);table.row_height_all(42);table.refresh();
 Fl_Box safety(24,612,850,42,"SAFETY MODE: No disks can be erased from this prototype.");safety.labelcolor(0xffd58aff);safety.labelsize(14);safety.align(FL_ALIGN_LEFT|FL_ALIGN_INSIDE);
 Fl_Button refresh(986,612,170,42,"Refresh devices");refresh.callback([](Fl_Widget*,void*p){static_cast<DriveTable*>(p)->refresh();},&table);
 win.end();win.show();return Fl::run();
}
