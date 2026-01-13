#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/set_bool.hpp"

using namespace std::placeholders;
class limitnumber:public rclcpp::Node{
    public:
    limitnumber() : Node("check_limit"){

    }
    private:
    rclcpp::Service<example_interfaces::srv::SetBool>::SharedPtr server_;
};
int main(int argc,char **argv){
    rclcpp::init(argc,argv);
    auto node=std::make_shared<limitnumber>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}