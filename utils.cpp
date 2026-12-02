#include "FEHUtility.h"

class RollingAverage{
    private:
        double total=0;
        int n=0;
    public:
        double get(){
            return total/n;
        }

        void add(int i){
            total+=i;
            n++;
        }
        void add(float i){
            total+=i;
            n++;
        }
        void add(double i){
            total+=i;
            n++;
        }
        void clear(){
            n=0;
            total=0;
        }
};

class FPSLog{
    private:
        RollingAverage fps;
        float t, last=0;
    public:
        void start(){
            t = TimeNow();
        };
        void end(){
            last = 1/(TimeNow()-t);
            fps.add(last);
        };
        double getAverage(){
            return fps.get();
        }
        void clear(){
            fps.clear();
        }
        double get(){
            return last;
        }
};