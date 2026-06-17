/** 
 * @file minimal_subscriber.cpp
 * @brief A simple ROS 2 subscriber node that listens for string messages on a topic 
 *
 */

#include "rclcpp/rclcpp.hpp" // ROS 2 C++ client library
#include "std_msgs/msg/string.hpp" // Standard message type for string data

using namespace std::chrono_literals;

using std::placeholders::_1; // Placeholder for callback function 

class MinimalSubscriber : public rclcpp::Node
{
public:
    MinimalSubscriber() : Node("minimal_subscriber")
    {
        subscription_ = create_subscription<std_msgs::msg::String>(
            "/cpp_example_topic", 10, std::bind(&MinimalSubscriber::topic_callback, this, _1));
        RCLCPP_INFO(get_logger(), "Minimal Subscriber has been started.");
    }
    
    void topic_callback(const std_msgs::msg::String::SharedPtr msg)
    {
        RCLCPP_INFO(get_logger(), "Received: '%s'", msg->data.c_str());
    }
private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MinimalSubscriber>());
    rclcpp::shutdown();
    return 0;
}