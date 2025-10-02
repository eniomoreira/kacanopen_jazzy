/*
 * Copyright (c) 2015-2016, Thomas Keh
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *    1. Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *
 *    2. Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *
 *    3. Neither the name of the copyright holder nor the names of its
 *       contributors may be used to endorse or promote products derived from
 *       this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */
 
#pragma once

#include "device.h"
#include "subscriber.h"
#include <rclcpp/rclcpp.hpp>

#include <std_msgs/std_msgs/msg/u_int8.hpp>
#include <std_msgs/std_msgs/msg/u_int16.hpp>
#include <std_msgs/std_msgs/msg/u_int32.hpp>
#include <std_msgs/std_msgs/msg/int8.hpp>
#include <std_msgs/std_msgs/msg/int16.hpp>
#include <std_msgs/std_msgs/msg/int32.hpp>
#include <std_msgs/std_msgs/msg/bool.hpp>
#include <std_msgs/std_msgs/msg/string.hpp>
 
#include <string>
#include <thread>

namespace kaco {

	/// This class provides a Publisher implementation for
	/// use with kaco::Bridge. It publishes a value from
	/// a device's dictionary.
	class EntrySubscriber : public Subscriber {

	public:

		/// Constructor
		/// \param node ROS2 node pointer
		/// \param device The CanOpen device
		/// \param entry_name The name of the entry. See device profile.
		/// \param access_method You can choose default/sdo/pdo method. See kaco::Device docs.
		EntrySubscriber(rclcpp::Node::SharedPtr node, Device& device, const std::string& entry_name, const WriteAccessMethod access_method = WriteAccessMethod::use_default);

		/// \see interface Subscriber
		void advertise() override;
        void set_subscribe_state(bool state) override;

	private:

		void receive_uint8(const std_msgs::msg::UInt8::SharedPtr msg);
		void receive_uint16(const std_msgs::msg::UInt16::SharedPtr msg);
		void receive_uint32(const std_msgs::msg::UInt32::SharedPtr msg);
		void receive_int8(const std_msgs::msg::Int8::SharedPtr msg);
		void receive_int16(const std_msgs::msg::Int16::SharedPtr msg);
		void receive_int32(const std_msgs::msg::Int32::SharedPtr msg);
		void receive_boolean(const std_msgs::msg::Bool::SharedPtr msg);
		void receive_string(const std_msgs::msg::String::SharedPtr msg);

		static const bool debug = false;

		// TODO: let the user change this?
		//static const unsigned queue_size = 10000;
		static const unsigned queue_size = 1;

		rclcpp::Subscription<std_msgs::msg::UInt8>::SharedPtr m_subscriber_uint8;
		rclcpp::Subscription<std_msgs::msg::UInt16>::SharedPtr m_subscriber_uint16;
		rclcpp::Subscription<std_msgs::msg::UInt32>::SharedPtr m_subscriber_uint32;
		rclcpp::Subscription<std_msgs::msg::Int8>::SharedPtr m_subscriber_int8;
		rclcpp::Subscription<std_msgs::msg::Int16>::SharedPtr m_subscriber_int16;
		rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr m_subscriber_int32;
		rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr m_subscriber_bool;
		rclcpp::Subscription<std_msgs::msg::String>::SharedPtr m_subscriber_string;
		
		std::string m_device_prefix;
		std::string m_name;

		Device& m_device;
		std::string m_entry_name;
		WriteAccessMethod m_access_method;
		Type m_type;

		bool m_subscribe_state;

	};

} // end namespace kaco