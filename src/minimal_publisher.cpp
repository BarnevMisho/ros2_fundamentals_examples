/** 
 * @file minimal_publisher.cpp
 * @brief A simple ROS 2 publisher node that publishes a string message to a topic 
 *
 */

#include "rclcpp/rclcpp.hpp" // ROS 2 C++ client library
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals; // for using time literals like 500ms

class MinimalPublisher : public rclcpp::Node
{
public:
  MinimalPublisher(): Node("minimal_publisher"), count_(0)
    {
        publisher_ = create_publisher<std_msgs::msg::String>("/cpp_example_topic", 10);
        timer_ = create_wall_timer(500ms, std::bind(&MinimalPublisher::timer_callback, this));

        RCLCPP_INFO(get_logger(), "Minimal Publisher has been started.");
    }

    void timer_callback()
    {
        auto message = std_msgs::msg::String();
        message.data = "Hello, ROS 2! Count: " + std::to_string(count_++);
        RCLCPP_INFO(get_logger(), "Publishing: '%s'", message.data.c_str());
        publisher_->publish(message);
    }
private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_; //The publisher object
    rclcpp::TimerBase::SharedPtr timer_;
    size_t count_;

};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv); // Initialize ROS 2
    rclcpp::spin(std::make_shared<MinimalPublisher>()); // Spin the node to keep it alive and processing callbacks
    rclcpp::shutdown(); // Shutdown ROS 2 when done
    return 0;
}