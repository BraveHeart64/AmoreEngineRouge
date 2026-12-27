#include <iostream>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <chrono>

class GameClock{
   private:
        std::chrono::steady_clock::time_point  prev_time;
        std::chrono::steady_clock::time_point  curr_time;
        double delta_time;
    
    public:

        double GetDeltaTime(){
                curr_time = std::chrono::steady_clock::now(); 
                delta_time = std::chrono::duration<double>(curr_time - prev_time).count();          
                prev_time = curr_time;
                return delta_time;
        }
    
        GameClock(){
            prev_time = std::chrono::steady_clock::now(); 
        }

};

class GameEngine{
    private:
        Window main_window;
        Display* dis;
        int screen;
        Window win;
        XEvent eve;
        KeySym input;
        bool run = true;
       const bool quit = false;

    public:
        void CreateWindow(){
            dis = XOpenDisplay(NULL);
            screen = DefaultScreen(dis);
            win = XCreateSimpleWindow(dis, RootWindow(dis,screen), 100, 100, 800, 600,1, BlackPixel(dis, screen), WhitePixel(dis,screen));
            XStoreName(dis,win,"AmoreGameEngine");
            XSelectInput(dis,win,ExposureMask    |     KeyPressMask |  KeyReleaseMask);
            XMapWindow(dis,win);
        }

    public: 
        void MainLoop(){

            
            while(run){
                XNextEvent(dis, &eve);    
                if(eve.type == KeyPress){
                    //run = false;
                    input = XLookupKeysym(&eve.xkey, 0);
                    switch(input){
                        case XK_Left:
                        // std::cout<<"Left key was pressed!"<<std::endl;
                        break;    
                
                        case XK_Right:
                        
                        break;    
    
                        case XK_Return:
            
                        break;

                        case XK_space:
            
                        break;

                        case XK_Escape:
            
                        break;

                    }


                } 
                
                if(eve.type == KeyRelease){
                    input = XLookupKeysym(&eve.xkey, 0);
                    switch(input){
                        case XK_Left:
                          //  std::cout<<"Left key was released!"<<std::endl;
                        break;    
                
                        case XK_Right:
                        
                        break;    
    
                        case XK_Return:
            
                        break;

                        case XK_space:
            
                        break;

                    
                        case XK_Escape:
                            run = quit;
                        break;

                    }

                    

                }       

            }

        XDestroyWindow(dis, win);
        XCloseDisplay(dis);
        }
};



int main()
{
    GameEngine test;
    test.CreateWindow();
    test.MainLoop();
    
    std::cout << "Hello from AmoreIDEInternal!" << '\n';
    return 0;
}