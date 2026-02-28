/** @file LightVisual.cpp
 *
 *  This software was created by Terry Welsh for the Intelligent Robotics Group
 *  at NASA Ames Research Center. Copies and derivatives of this file must
 *  retain this paragraph. There are no other restrictions on the use of this
 *  software.
 *
 *  @author Terry Welsh (terence.m.welsh@nasa.gov)
 */
// clang-format off
#include <rclcpp/rclcpp.hpp>
#include <OgreSceneManager.h>
#include <OgreLight.h>

#include "LightVisual.hpp"
// clang-format on

namespace rviz_lighting {

LightVisual::LightVisual(Ogre::SceneManager *scene_manager = nullptr,
                         Ogre::SceneNode *parent_node = nullptr) {
  scene_manager_ = scene_manager;
  if (scene_manager_) {
    // Generate a unique name to avoid Ogre duplicate resource crash
    static int light_counter = 0;
    std::string light_name = "RvizLight_" + std::to_string(light_counter++);

    printf("DEBUG: Creating light: %s\n", light_name.c_str());
    light_ = scene_manager_->createLight(light_name);
  }
}

LightVisual::~LightVisual() { scene_manager_->destroyLight(light_); }

void LightVisual::setEnabled(bool enabled) { light_->setVisible(enabled); }

void LightVisual::setLightType(int type) {
  light_->setType(Ogre::Light::LightTypes(type));
}

void LightVisual::setDiffuseColor(float r, float g, float b) {
  light_->setDiffuseColour(r, g, b);
}

void LightVisual::setSpecularColor(float r, float g, float b) {
  light_->setSpecularColour(r, g, b);
}

void LightVisual::setDirection(const Ogre::Vector3 &dir) {
  light_->setDirection(dir);
}

void LightVisual::setPosition(const Ogre::Vector3 &pos) {
  light_->setPosition(pos);
}

void LightVisual::setOuterAngle(float angle) {
  light_->setSpotlightOuterAngle(Ogre::Radian(angle));
}

void LightVisual::setFalloff(float falloff) {
  light_->setSpotlightFalloff(falloff);
}

} // end namespace rviz_lighting
