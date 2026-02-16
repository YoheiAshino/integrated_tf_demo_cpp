#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "geometry_msgs/msg/point_stamped.hpp"

using namespace std::chrono_literals;

class TransformerNode : public rclcpp::Node {
public:
  TransformerNode()
  : Node("transformer_node"), buffer_(this->get_clock()), listener_(buffer_)
  {
    sub_ = create_subscription<geometry_msgs::msg::PointStamped>(
      "/sensor/point_bl", 10,
      std::bind(&TransformerNode::on_msg, this, std::placeholders::_1));

    pub_ = create_publisher<geometry_msgs::msg::PointStamped>("/sensor/point_map", 10);

    RCLCPP_INFO(get_logger(), "Transforming PointStamped: base_link -> map");
  }

private:
  void on_msg(const geometry_msgs::msg::PointStamped::SharedPtr msg)
  {
    try {
      // msgの時刻に合わせて変換（存在しない場合は例外）
      auto tf = buffer_.lookupTransform("map", msg->header.frame_id, tf2::TimePointZero);

      geometry_msgs::msg::PointStamped out;
      tf2::doTransform(*msg, out, tf);
      out.header.frame_id = "map";

      pub_->publish(out);
    } catch (const tf2::TransformException &ex) {
      RCLCPP_WARN(get_logger(), "TF failed: %s", ex.what());
    }
  }

  tf2_ros::Buffer buffer_;
  tf2_ros::TransformListener listener_;
  rclcpp::Subscription<geometry_msgs::msg::PointStamped>::SharedPtr sub_;
  rclcpp::Publisher<geometry_msgs::msg::PointStamped>::SharedPtr pub_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TransformerNode>());
  rclcpp::shutdown();
  return 0;
}
