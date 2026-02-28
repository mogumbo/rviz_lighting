/** @file LightDisplay.h
 *
 *  This software was created by Terry Welsh for the Intelligent Robotics Group
 *  at NASA Ames Research Center. Copies and derivatives of this file must
 *  retain this paragraph. There are no other restrictions on the use of this
 *  software.
 *
 *  @author Terry Welsh (terence.m.welsh@nasa.gov)
 */

#ifndef LIGHT_DISPLAY_H
#define LIGHT_DISPLAY_H
// clang-format off
#include <OgreVector.h>
#include <OgreQuaternion.h>
#include <rviz_common/display.hpp>
// clang-format on

namespace Ogre {
class SceneNode;
}

namespace rviz_common {
namespace properties {
class ColorProperty;
class EnumProperty;
class FloatProperty;
class TfFrameProperty;
class VectorProperty;
} // namespace properties
} // namespace rviz_common

namespace rviz_lighting {

class LightVisual;

// This class represents a light in the scene
/**
 * \class LightDisplay
 * \brief This class represents a light in the scene (directional, point, or
 * spot light)
 */
class LightDisplay : public rviz_common::Display {
  Q_OBJECT
public:
  // RViz requires plugins to use default constructor with no arguments
  LightDisplay();
  virtual ~LightDisplay();

  /** @brief Update position and direction of light (necessary if it is attached
   * to a moving tf frame) */
  virtual void update(float wall_dt, float ros_dt);

protected:
  virtual void onInitialize() override;

  virtual void onEnable() override;

  virtual void onDisable() override;

  virtual void reset() override;

private Q_SLOTS:
  void updateLightType();
  void updateDiffuseColor();
  void updateSpecularColor();
  void updateDirection();
  void updatePosition();
  void updateOuterAngle();
  void updateFalloff();

private:
  // Wrapper around an Ogre::Light and anything else that affects the Ogre scene
  LightVisual *visual_;

  // User-editable property variables
  rviz_common::properties::TfFrameProperty *frame_property_;
  rviz_common::properties::EnumProperty *light_type_property_;
  rviz_common::properties::ColorProperty *diffuse_property_;
  rviz_common::properties::ColorProperty *specular_property_;
  rviz_common::properties::VectorProperty *direction_property_;
  rviz_common::properties::VectorProperty *position_property_;
  rviz_common::properties::FloatProperty *outer_angle_property_;
  rviz_common::properties::FloatProperty *falloff_property_;

  Ogre::Quaternion frame_orientation_;
  Ogre::Vector3 frame_position_;
};

} // end namespace rviz_lighting

#endif
