//-------------------------------------------------------------------------------------------------------------------
//【文件名】                         View.hpp
//【功能模块和目的】                  界面类View类的声明
//【开发者及日期】                    罗昊 2025/7/29
//【更改记录】                        无
//-------------------------------------------------------------------------------------------------------------------

#ifndef VIEW_HPP
#define VIEW_HPP
#include "Controller.hpp"
#include <string>
#include <vector>
#include <memory>
#include <cstddef>

//-------------------------------------------------------------------------------------------------------------------
//【类名】             View
//【功能】             界面类，程序入口，实现用户交互，调用controller控制器
//【接口说明】         默认构造函数 
//                    虚析构函数 
//                    拷贝构造函数删除
//                    赋值构造函数删除
//                    为了派生时快速修改，以下函数均为虚函数：
//                    虚函数：显示主菜单界面
//                    虚函数：显示导入模型界面
//                    虚函数：显示导出模型界面
//                    虚函数：显示编辑模型界面
//                    虚函数：显示添加层界面
//                    虚函数：显示删除构成元素界面
//                    虚函数：显示偏置修改界面
//                    虚函数：显示连接指定神经元界面
//                    虚函数：显示模型信息界面
//                    虚函数：显示人工神经网络模型验证界面
//                    虚函数：显示人工神经网络推理运行界面
//【开发者及日期】     罗昊/2025/7/29
//【更改记录】         无
//-------------------------------------------------------------------------------------------------------------------

class View{
public:
    //------------------------------------------------------------------
    //必备隐性行为：
    //------------------------------------------------------------------
    //默认构造函数
    View();
    //虚析构函数
    virtual ~View() = default;
    //拷贝构造函数删除
    View(const View& other) = delete;
    //赋值构造函数删除
    View& operator=(const View& other) = delete;
protected:
    //------------------------------------------------------------------
    //为了派生时快速修改，以下函数均为虚函数：
    //------------------------------------------------------------------
    //显示主菜单界面
    virtual std::string ShowMainMenu() const;
    //显示导入模型界面
    virtual std::string ShowImportNetwork() const;
    //显示导出模型界面
    virtual std::string ShowExportNetwork() const;
    //显示编辑模型界面
    virtual std::string ShowEditNetwork() const;
    //显示添加层界面
    virtual std::string ShowAddLayer() const;
    //显示删除构成元素界面
    virtual std::string ShowRemove() const;
    //显示偏置修改界面
    virtual std::string ShowSetBias() const;
    //显示连接指定神经元界面
    virtual std::string ShowConnectNeurons() const;
    //显示模型信息界面
    virtual std::string ShowListInfo() const;
    //显示人工神经网络模型验证界面
    virtual std::string ShowIsValid() const;
    //显示人工神经网络推理运行界面
    virtual std::string ShowRunning() const;
};
#endif