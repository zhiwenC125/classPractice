#include<iostream>
#include<string>
#include<random>
#include<vector>

class Sensor{
    protected:
        static int sensorCount; // 记录已经可以激活的传感器的数量
        int id; // 传感器的id
        std::string name; // 传感器的类型
    public:
        Sensor(int id_, std::string name_): id(id_), name(name_){
            // 初始化传感器的信息
            sensorCount++;
            std::cout << this->name << "(id:" << this->id <<  ")" << "was added " <<
            sensorCount << (sensorCount > 1 ? " sensors ": " sensor ") 
            << (sensorCount > 1 ? " have ": " has ") << " been actiavted" << std::endl;
        }
        virtual float readData() = 0;

        const int getID(){ // 返回传感器的ID
            return id;
        }

        const std::string getName(){ // 返回出去传感器种类的读数
            return name;
        }

        virtual ~Sensor(){
            // 激活传感器减免
            sensorCount--;
            std::cout << name << " has been deactivated, " << sensorCount 
            << (sensorCount > 1 ? " sensors ": " sensor ") 
            << (sensorCount > 1 ? " are ": " is ") << " still working" << std::endl;
        }
};
int Sensor::sensorCount = 0; // 初始化静态变量

class TemperatureSensor: public Sensor{
    private:
        std::mt19937 gen;
    protected:
        float *history; // 设立指针再对上存储十次的温度记录
        int historySize = 10;
    public:
        TemperatureSensor(int _id, std::string _name): Sensor(_id, _name){
            history = new float[historySize]{0.}; // 开辟一个堆区记录数据
        }

        TemperatureSensor(const TemperatureSensor& OtherSnesor):Sensor(OtherSnesor){
            // 子类没有默认构造函数进行初始化，所以要调用父类的构造函数
            this->history = new float[historySize];

            for(int i = 0; i < this->historySize; i++){
                this->history[i] = OtherSnesor.history[i];
            }
            std::cout << "We have copy a data from other temperature sensor" << std::endl;
        }

        TemperatureSensor &operator=(const TemperatureSensor &OtherSensor){
            // 这个属于赋值符号重载用于数据的备份
            if(this == &OtherSensor) return *this;
            delete []history;

            this->history = new float[historySize];
            for(int i = 0; i < 10; i++){
                this->history[i] = OtherSensor.history[i];
            }
            return *this; // 返回一个类实体交给外部类变量，支持多等号赋值
        } 

        float readData() override{
            std::uniform_real_distribution<float> dis(20.0f, 100.0f);
            float val = dis(gen); // 生成随机数

            for(int i = 0; i < historySize; i++){
                if (history[i] != 0) history[i] = val;
            }

            return val; // 将温度返回出来
        }

        ~TemperatureSensor(){
            delete []history;
            std::cout << "The temperature sensor's history has been clear" << std::endl;
        }
};

class PressureSensor: public Sensor{
    public:
        std::mt19937 gen;
        // 初始化压力传感器
        PressureSensor(int _id, std::string _name): Sensor(_id, _name){};
        // 读取大气压数据
        float readData() override{
            std::uniform_real_distribution<float> dis(950.0f, 1050.0f);
            float pressure = dis(gen);
            return pressure;
        }
};

class MonitorSystem {
    private:
        std::vector<Sensor*> sensor; // 因为子类和父类的sensor都是向申请的对象

    public:
        void uninstallation(int id){
            // 这个的目的主要是为了将一些不工作的去除
            for (auto it = sensor.begin(); it != sensor.end(); it++){
                if((*it)->getID() == id){
                    delete *it; // 删除这个点位的数据；
                    sensor.erase(it);
                }
            }
            std::cout << "id " << id << " sensor is not valid in the system" << std::endl;

        }

        void installation(Sensor *s){ // 将传感器压入监控系统里面
            sensor.push_back(s); // 将传感器压入操作
        }
        void showWorkingSensor(){
            for(auto &s : sensor){ // auto &s是为了防止二次释放
                std::cout << "--------------------------------------------------------" << std::endl;
                std::cout << "Instrument: " << s->getName() << "read " << s->readData() << std::endl;

            }
        }

        ~MonitorSystem(){ // 清楚所有动态分配的对象
            for(auto &s: sensor){
                if(s != nullptr) delete s;
            }

            sensor.clear();
            std::cout << "ALL the sensors have been released" << std::endl;
        }
};

int main(){
    using namespace std;
    // TemperatureSensor tempSensor(101, "temp1");
    // tempSensor.
    MonitorSystem myGateway;

    // 1. 动态创建对象 (Heap Allocation)
    cout << "--- Step 1: Insert the device ---" << endl;
    myGateway.installation(new TemperatureSensor(101, "Computer room thermometer"));
    myGateway.installation(new PressureSensor(202, "Boiler pressure gauge"));

    // 2. 正常运行
    myGateway.showWorkingSensor();

    // 3. 测试热插拔释放内存
    cout << "--- Step 2: Uninstall a single device ---" << endl;
    myGateway.uninstallation(101);

    // 4. 系统退出时的自动清理
    cout << "--- Step 3: Exit the program ---" << endl;
    return 0; 
    // myGateway 作用域结束，调用其析构函数释放剩余的 202 号传感器

}