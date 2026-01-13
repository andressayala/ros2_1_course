#include "rclcpp/rclcpp.hpp"
#include "my_battery_interfaces/msg/led_panel_status.hpp"
#include "my_battery_interfaces/msg/battery_level.hpp"
#include "my_battery_interfaces/srv/battery_led.hpp"
using namespace std::chrono_literals;
using namespace std::placeholders;
class BatteryLevelNode:public rclcpp::Node{
    public:
    BatteryLevelNode() : Node("battery_level"){
        publisher_=this->create_publisher<my_battery_interfaces::msg::BatteryLevel>
        ("battery_level",10);
        client_=this->create_client<my_battery_interfaces::srv::BatteryLed>
        ("set_led");
        timer_=this->create_wall_timer(1s,std::bind(&BatteryLevelNode::batterylevel,this));
        RCLCPP_INFO(this->get_logger(),"Battery status started");
    }
    void updateLed(int led,bool status){
            while(!client_->wait_for_service(0.9s)){RCLCPP_WARN(this->get_logger(),"LEDS OFFLINE");}
            auto request=std::make_shared<my_battery_interfaces::srv::BatteryLed::Request>();
            request->lednumber=led;
            request->power=status;
            client_->async_send_request(request,std::bind(&BatteryLevelNode::callback,this,_1));
        }
    private:
    void callback(rclcpp::Client<my_battery_interfaces::srv::BatteryLed>::SharedFuture future){
        auto response=future.get();
        bool status=response->status;
        if(status){RCLCPP_INFO(this->get_logger(),"Led updated");}
    }
    void batterylevel(){
        auto msg2=my_battery_interfaces::msg::BatteryLevel();
        if (seconds>5){seconds=1;} else{seconds++;}
        switch(seconds){
            case 1: level=75; break;
            case 2: level=50; break;
            case 3: level=25; break;
            case 4: level=0;  break;
            case 5: level=50; break;
            case 6: level=100;break;
            default: break;
        }
        if(level==0){this->updateLed(3,1);}
        if(level==100){this->updateLed(3,0);}
        msg2.batterylevel=level;
        publisher_->publish(msg2);
    }
    rclcpp::Publisher<my_battery_interfaces::msg::BatteryLevel>::SharedPtr publisher_;
    rclcpp::Client<my_battery_interfaces::srv::BatteryLed>::SharedPtr client_;
    rclcpp::TimerBase::SharedPtr timer_;
    std::int16_t seconds;
    std::int16_t level;
};
int main(int argc,char **argv){
    rclcpp::init(argc,argv);
    auto node=std::make_shared<BatteryLevelNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}