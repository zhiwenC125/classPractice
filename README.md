# 动态传感器管理(Dynamic sensor management) - 传感器监控系统 C++ 实现
## 📌 项目简介
本项目是一个基于 C++ 开发的轻量级动态传感器监控系统。它模拟了在嵌入式系统或工业监控场景中，如何通过面向对象的方法管理多种不同类型的传感器（如温度、压力传感器）。

该项目重点展示了 多态性 (Polymorphism)、深拷贝 (Deep Copy)、动态内存管理以及简单的热插拔 (Hot-swap) 逻辑实现。

## 🛠️ 实现的核心功能
1. 传感器基类抽象 (OOP Abstraction)
   * **多态接口**：定义了一个抽象基类 Sensor，通过 virtual float readData() = 0 纯虚函数强制要求所有子类实现数据读取逻辑。

   * **静态成员管理**：使用静态变量 sensorCount 实时追踪系统中当前激活的传感器总数。

   * **虚析构函数**：通过 virtual ~Sensor() 确保在通过基类指针删除子类对象时，能够正确调用子类的析构函数，防止内存泄漏。

2. 子类特化实现 (Encapsulation)
   * TemperatureSensor (温度传感器)：

     * **动态历史记录**：利用堆内存 (new float[]) 维护一个最近 10 次采集的数据缓冲区。

     * **正规类 (Canonical Class) 设计**：实现了拷贝构造函数和赋值运算符重载 (operator=)，通过深拷贝 (Deep Copy) 确保传感器对象在备份或传递时不会出现指针悬挂。

   * PressureSensor (压力传感器)：

     * 展示了简单的继承实现，利用 <random> 库模拟生成 950hPa - 1050hPa 的大气压读数。

3. 监控管理系统 (System Management)
   * 容器化管理：使用 std::vector<Sensor*> 存储传感器指针，实现对不同类型传感器的统一调度。

   * 生命周期管理：

     * Installation (挂载)：支持动态添加新传感器。

     * Uninstallation (卸载)：实现了“热插拔”模拟，根据 ID 查找并安全销毁特定传感器对象，同时清理内存并从容器中移除。

     * 自动清理：MonitorSystem 的析构函数会自动遍历并释放所有剩余的动态分配传感器，体现了 RAII (资源获取即初始化) 的思想。

## 💻 代码示例
在 main.cpp 中演示了完整的业务流程：

1. 动态在堆上创建传感器对象。
    ```cpp
    TemperatureSensor(int _id, std::string _name): Sensor(_id, _name){
            history = new float[historySize]{0.}; // 开辟一个堆区记录数据
        }
    ```
2. 将对象注册到监控网关 MonitorSystem。
   ```cpp
    private:
        std::vector<Sensor*> sensor; // 因为子类和父类的sensor都是向申请的对象
        // ......
        void installation(Sensor *s){ // 将传感器压入监控系统里面
            sensor.push_back(s); // 将传感器压入操作
        }
    ```
3. 循环调用多态接口读取实时数据。
    ```cpp
    void showWorkingSensor(){
            for(auto &s : sensor){ // auto &s是为了防止二次释放
                std::cout << "--------------------------------------------------------" << std::endl;
                std::cout << "Instrument: " << s->getName() << "read " << s->readData() << std::endl;

            }
        }
    ```
4. 手动卸载特定 ID 的传感器并验证内存释放。
    ```cpp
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

    ```
5. 程序退出时触发系统级的自动资源回收。
    ```cpp
    class Sensor{
        public:
        //......function
        // 传感器自动的资源回收
            virtual ~Sensor(){
                    // 激活传感器减免
                    sensorCount--;
                    std::cout << name << " has been deactivated, " << sensorCount 
                    << (sensorCount > 1 ? " sensors ": " sensor ") 
                    << (sensorCount > 1 ? " are ": " is ") << " still working" << std::endl;
                }
    }
    // 具体类型传感器的资源回收
    class TemperatureSensor{
        public:
            //......function
            ~TemperatureSensor(){ // 析构函数实现防止内存泄漏
                    delete []history;
                    std::cout << "The temperature sensor's history has been clear" << std::endl;
            }
    }
    // 系统级别自动资源的回收
    class MonitorSystem{
        public:
            //......function
            ~MonitorSystem(){ // 清楚所有动态分配的对象
                    for(auto &s: sensor){
                        if(s != nullptr) delete s; // 单个传感器资源的回收
                    }
                    sensor.clear();
                    std::cout << "ALL the sensors have been released" << std::endl;
            }
    }
    ```
## 🚀 未来改进方向
* 引入智能指针：使用 std::unique_ptr 或 std::shared_ptr 替代手动 new/delete，进一步提升内存安全性。

* 线程安全：在多任务环境下（如 RTOS），为传感器数据的读写添加互斥锁 (Mutex)。

* 工厂模式：引入工厂模式来统一创建传感器对象，隐藏具体的实例化细节。