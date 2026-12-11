#pragma once
struct DevStageMenu {
 bool open=false;int choice=0;
 int update(bool up,bool down,bool confirm,bool cancel,bool toggle){
  if(toggle){open=!open;return -1;}
  if(!open)return -1;
  if(cancel){open=false;return -1;}
  if(up)choice=(choice+3)%4;
  if(down)choice=(choice+1)%4;
  if(confirm){open=false;return choice;}
  return -1;
 }
};
