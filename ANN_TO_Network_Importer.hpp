//-------------------------------------------------------------------------------------------------------------------
//【文件名】            ANN_TO_Network_Importer.hpp
//【功能模块和目的】     ANN_TO_Network_Importer类的声明，继承Importer，实现导入ANN文件存入Network的功能
//【开发者及日期】      罗昊 2025/7/29
//【更改记录】          无
//-------------------------------------------------------------------------------------------------------------------

#ifndef ANN_TO_NETWORK_IMPORTER_HPP
#define ANN_TO_NETWORK_IMPORTER_HPP
#include "Network.hpp"
#include "Importer.hpp"
#include <vector>
#include <string>
#include <memory>

//-------------------------------------------------------------------------------------------------------------------
//【类名】             ANN_TO_Network_Importer
//【功能】             ANN_TO_Network_Importer类的声明，继承Importer，实现导入ANN文件存入Network的功能
//【接口说明】         继承得到Importer全部接口
//                    必备隐性行为：
//                    构造函数 ANN_TO_Network_Importer();
//                    析构函数 virtual ~ANN_TO_Network_Importer();
//                    拷贝构造函数删除
//                    赋值构造函数删除
//
//                    Getters:
//                    导入ANN文件到Network对象
//                        Network Import(const std::string& FileName) const;
//                    传入Network对象和文件名，导入ANN文件到Network对象
//                        void Import(const std::string& FileName, Network& AT) const;
//                    注册.ann文件导入器
//                        static void RegisterImporter();
//【开发者及日期】     罗昊 2025/7/29
//【更改记录】         无
//-------------------------------------------------------------------------------------------------------------------
class ANN_TO_Network_Importer: public Importer<Network>{
public:
    //------------------------------------------------------------------
    //必备隐性行为：
    //------------------------------------------------------------------
    //构造函数
    ANN_TO_Network_Importer();
    //虚析构函数
    virtual ~ANN_TO_Network_Importer() = default;
    //拷贝构造函数删除
    ANN_TO_Network_Importer(const ANN_TO_Network_Importer& other) = delete;
    //赋值构造函数删除
    ANN_TO_Network_Importer& operator=(const ANN_TO_Network_Importer& other) = delete;
    //------------------------------------------------------------------
    //Getters:
    //------------------------------------------------------------------
    //导入ANN文件到Network对象
    Network Import(const std::string& FileName) const override;
    //传入Network对象和文件名，导入ANN文件到Network对象
    void Import(const std::string& FileName, Network& AT) const override; 
    //注册.ann文件导入器
    static void RegisterImporter();
};
#endif