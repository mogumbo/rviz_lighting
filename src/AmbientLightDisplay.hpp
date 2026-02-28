/** @file AmbientLightDisplay.h
 *
 *  This software was created by Terry Welsh for the Intelligent Robotics Group
 *  at NASA Ames Research Center. Copies and derivatives of this file must
 *  retain this paragraph. There are no other restrictions on the use of this
 *  software.
 *
 *  @author Terry Welsh (terence.m.welsh@nasa.gov)
 */

#ifndef AMBIENT_LIGHT_DISPLAY_H
#define AMBIENT_LIGHT_DISPLAY_H
#include <OgreQuaternion.h>
#include <OgreVector.h>
#include <rviz_common/display.hpp>

namespace rviz_common::properties {
class ColorProperty;
}

namespace rviz_lighting {

/**
 * \class AmbientLightDisplay
 * \brief This class wraps OGRE::SceneManager::setAmbientLight()
 *
 * \todo: make it so you can add only one AmbientLight to an rviz config
 */
class AmbientLightDisplay : public rviz_common::Display {
  Q_OBJECT
public:
  // RViz requires plugins to use default constructor with no arguments
  AmbientLightDisplay();
  ~AmbientLightDisplay();

protected:
  void onInitialize() override;

  void onEnable() override;

  void onDisable() override;

  void reset() override;

private Q_SLOTS:
  void updateColor();

private:
  // User-editable property variables
  rviz_common::properties::ColorProperty *color_property_;
};

} // end namespace rviz_lighting

#endif
