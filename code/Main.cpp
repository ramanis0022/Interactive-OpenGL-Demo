/// \file Main.cpp
/// \brief Declaration of main function, helper functions, and helper classes.
/// \author Gary M. Zopetti, Chad Hogg, Sohil Ramani
/// \version A08
///
/// This is a fairly simple program that uses OpenGL 3.3 to draw a scene.  It
///   allows limited movement of a very simple virtual camera.

/******************************************************************/
// System includes
#include <cstdio>
#include <cstdlib>

// Use GLEW so we can access the latest OpenGL functionality
// Always include GLEW before GLFW!
#include <GL/glew.h>
// Use GLFW so we can create windows and handle events in a
//   platform-independent way
#include <GLFW/glfw3.h>

/******************************************************************/
// Local includes
#include "Camera.hpp"
#include "KeyBuffer.hpp"
#include "MouseBuffer.hpp"
#include "MyScene.hpp"
#include "MyScenePresentation.hpp"
#include "RealOpenGLContext.hpp"
#include "Scene.hpp"
#include "ShaderProgram.hpp"
/******************************************************************/
// Local types

/******************************************************************/
// Global variables

/// \brief The OpenGLContext through which all OpenGL calls will be made.
///
/// This should be allocated in ::init and deallocated in ::releaseGlResources.
OpenGLContext* g_context;

// We use one VAO for each object we draw
/// \brief A collection of the VAOs for each of the objects we want to draw.
///
/// This will be filled in initScene, and its contents need to be deleted in
///   releaseGlResources.
Scene* g_scene;
/// \brief The ShaderProgram for meshes that provide their own colors.
///
/// This should be allocated in ::initShaders and deallocated in
///   ::releaseGlResources.
ShaderProgram* g_shaderProgramColors;

/// \brief The ShaderProgram for meshes that provide normal vectors, which
///   computes colors from them.
///
/// This should be allocated in ::initShaders and deallocated in
///   ::releaseGlResources.
ShaderProgram* g_shaderProgramNormals;

/// \brief The Camera that views the Scene.
///
/// This should be allocated in ::initCamera and deallocated in
///   ::releaseGlResources.
Camera* g_camera;

/// \brief A buffer for tracking which keys are currently pressed.
KeyBuffer g_keyBuffer;

/// \brief A buffer for tracking mouse controls
MouseBuffer g_mouseBuffer;

/// \brief The current vertical field of view (degrees) used by the symmetric
///   perspective projection.  Changed by scrolling.
double g_verticalFov = 50.0;

/// \brief The current window aspect ratio (width / height).  Changed when the
///   window is resized.
double g_aspectRatio = 800.0 / 600.0;

/// \brief Near and far clip distances used by the symmetric perspective.
const double SYMMETRIC_NEAR_Z = 0.01;
const double SYMMETRIC_FAR_Z = 40.0;
/******************************************************************/
// Function prototypes

/// \brief Initializes all libraries and global variables.
/// \param[out] window A pointer that will be filled with a GLFWwindow.
///
/// This should be called once at the beginning of the application.
void
init (GLFWwindow*& window);

/// \brief Initializes the GLFW library.  Should only be called by ::init.
void
initGlfw ();

/// \brief Initializes the GLEW library.  Should only be called by ::init.
void
initGlew ();

/// \brief Creates and initializes the window.  Should only be called by
///   ::init.
/// \param[out] window A pointer that will be filled with a GLFWwindow.
void
initWindow (GLFWwindow*& window);

/// \brief Re-renders the window.  This should be called whenever the window
///   size changes.
/// \param[in] window The GLFWwindow to reset.
/// \param[in] width The new width of the window.
/// \param[in] height The new height of the window.
void
resetViewport (GLFWwindow* window, int width, int height);

/// \brief Creates the Scene.  Should only be called by ::init.
void
initScene ();

/// \brief Creates the ShaderProgram.  Should only be called by ::init.
void
initShaders ();

/// \brief Initializes the Camera.  Should only be called by ::init.
void
initCamera ();

/// \brief Moves geometric objects around using game logic.  This should be
///   called for every frame.
/// \param[in] time The number of seconds since the previous update.
void
updateScene (double time);

/// \brief Draws the Scene onto the window.  This should be called for every
///   frame.
/// \param[in] window The GLFWwindow to draw in.
void
drawScene (GLFWwindow* window);

//// \brief Records keyboard input.
/// \param[in] window The GLFWwindow the input came from.
/// \param[in] key The key that was pressed or released.
/// \param[in] scanCode The system-specific scancode of the key.
/// \param[in] action What happened to the key.
/// \param[in] modifiers Which modifier keys were depressed.
void
recordKeys (GLFWwindow* window, int key, int scanCode, int action,
            int modifiers);

/// \brief Records mouse cursor position changes.
void
recordCursorPosition (GLFWwindow* window, double xPos, double yPos);

/// \brief Records mouse button actions.
void
recordMouseButton (GLFWwindow* window, int button, int action, int modifiers);

/// \brief Records mouse wheel scrolling, which zooms the field of view.
/// \param[in] window The GLFWwindow the input came from.
/// \param[in] xOffset The amount scrolled horizontally (ignored).
/// \param[in] yOffset The amount scrolled vertically.
void
recordScroll (GLFWwindow* window, double xOffset, double yOffset);

/// \brief Moves and rotates the camera based on currently pressed keys.
void
processKeys ();

/// \brief Cleans up all resources as program exits.
void
releaseGlResources ();

/// \brief Prints an error from GLFW.
/// \param[in] error The error code.
/// \param[in] description The error text.
void
outputGlfwError (int error, const char* description);

/******************************************************************/

/// \brief Runs our program.
/// \param[in] argc The number of command-line arguments, which we ignore.
/// \param[in] argv The array of command-line-arguments, which we ignore.
int
main (int argc, char* argv[])
{
  GLFWwindow* window;
  init (window);

  // Game/render loop
  double previousTime = glfwGetTime ();
  while (!glfwWindowShouldClose (window))
  {
    double currentTime = glfwGetTime ();
    // Compute frame times, which we can use later for frame rate computation,
    //   animation, and physics.
    double deltaTime = currentTime - previousTime;
    previousTime = currentTime;
    updateScene (deltaTime);
    drawScene (window);
    // Process events in the event queue, which results in callbacks
    //   being invoked.
    glfwPollEvents ();
    processKeys ();
  }

  releaseGlResources ();
  // Destroying the window destroys the OpenGL context
  glfwDestroyWindow (window);
  glfwTerminate ();

  return EXIT_SUCCESS;
}

/******************************************************************/

void
init (GLFWwindow*& window)
{
  g_context = new RealOpenGLContext ();
  // Always initialize GLFW before GLEW
  initGlfw ();
  initWindow (window);
  initGlew ();
  initShaders ();
  initCamera ();
  initScene ();
}

/******************************************************************/

void
initGlfw ()
{
  glfwSetErrorCallback (outputGlfwError);
#ifdef __APPLE__
  // On Mac, use the Cocoa backend.
  glfwInitHint (GLFW_PLATFORM, GLFW_PLATFORM_COCOA);
#else
  // On Linux, use Wayland's X11 compatibility layer rather than Wayland itself.
  glfwInitHint (GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif
  if (!glfwInit ())
  {
    fprintf (stderr, "Failed to init GLFW -- exiting\n");
    exit (EXIT_FAILURE);
  }
}

/******************************************************************/

void
initWindow (GLFWwindow*& window)
{
  glfwWindowHint (GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint (GLFW_CONTEXT_VERSION_MINOR, 3);
#ifdef __APPLE__
  // Necessary on MacOS! Was needed in one case on Linux too.
  glfwWindowHint (GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  glfwWindowHint (GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif
  window = glfwCreateWindow (800, 600, "OpenGL Engine", nullptr, nullptr);
  if (window == nullptr)
  {
    fprintf (stderr, "Failed to init the window -- exiting\n");
    glfwTerminate ();
    exit (EXIT_FAILURE);
  }
  glfwSetWindowPos (window, 200, 100);

  glfwMakeContextCurrent (window);
  // Swap buffers after 1 frame
  glfwSwapInterval (1);
  glfwSetKeyCallback (window, recordKeys);
  glfwSetCursorPosCallback (window, recordCursorPosition);
  glfwSetMouseButtonCallback (window, recordMouseButton);
  glfwSetScrollCallback (window, recordScroll);
  glfwSetFramebufferSizeCallback (window, resetViewport);

  // Specify background color
  g_context->clearColor (0.0f, 0.0f, 0.0f, 1.0f);
  // Enable depth testing so occluded surfaces aren't drawn
  g_context->enable (GL_DEPTH_TEST);
  // Enable the culling of back-facing triangles
  // A triangle must be wound CCW in window coordinates to be front facing
  // If it is wound CW it is back facing and will NOT be displayed!
  g_context->enable (GL_CULL_FACE);
  // The next two setting are default, but we'll be explicit.
  g_context->frontFace (GL_CCW);
  g_context->cullFace (GL_BACK);
  // Set initial viewport size
  int width, height;
  glfwGetFramebufferSize (window, &width, &height);
  g_context->viewport (0, 0, width, height);
  if (height > 0)
  {
    g_aspectRatio = static_cast<double> (width) / height;
  }
}

/******************************************************************/

void
initGlew ()
{
  GLenum status = glewInit ();
  if (status != GLEW_OK)
  {
    fprintf (stderr,
             "Failed to initialize GLEW -- exiting"
             " (%s).\n",
             glewGetErrorString (status));
    exit (EXIT_FAILURE);
  }
  const GLubyte* version = glewGetString (GLEW_VERSION);
  fprintf (stderr, "Using GLEW version %s.\n", version);
  version = g_context->getString (GL_VERSION);
  fprintf (stderr, "Using OpenGL version %s\n", version);
}

/******************************************************************/

void
resetViewport (GLFWwindow* window, int width, int height)
{
  // Render into entire window
  // Origin for window coordinates is lower-left of window
  g_context->viewport (0, 0, width, height);

  // A minimized window can have a height of 0; avoid dividing by zero.
  if (width > 0 && height > 0)
  {
    g_aspectRatio = static_cast<double> (width) / height;
    // Resizing always switches to a symmetric perspective projection.
    g_camera->setProjectionSymmetricPerspective (
      g_verticalFov, g_aspectRatio, SYMMETRIC_NEAR_Z, SYMMETRIC_FAR_Z);
  }
}

/******************************************************************/

void
initScene ()
{
  g_scene = new MyScenePresentation (g_context, g_shaderProgramColors,
                                     g_shaderProgramNormals);
};

/******************************************************************/

void
initShaders ()
{
  g_shaderProgramColors = new ShaderProgram (g_context);
  g_shaderProgramColors->createVertexShader ("Vec3.vert");
  g_shaderProgramColors->createFragmentShader ("Vec3.frag");
  g_shaderProgramColors->link ();
  g_shaderProgramNormals = new ShaderProgram (g_context);
  g_shaderProgramNormals->createVertexShader ("Phong.vert");
  g_shaderProgramNormals->createFragmentShader ("Phong.frag");
  g_shaderProgramNormals->link ();
}

/******************************************************************/

void
initCamera ()
{
  float verticalFov = static_cast<float> (g_verticalFov);
  float aspectRatio = static_cast<float> (g_aspectRatio);
  float nearZ = static_cast<float> (SYMMETRIC_NEAR_Z);
  float farZ = static_cast<float> (SYMMETRIC_FAR_Z);

  g_camera =
    new Camera (Vector3 (0.0f, 0.0f, 12.0f), Vector3 (0.0f, 0.0f, 1.0f), nearZ,
                farZ, aspectRatio, verticalFov);
}

/******************************************************************/

void
updateScene (double time)
{
  // No updates in this simple program.
}

/******************************************************************/

void
drawScene (GLFWwindow* window)
{
  g_context->clear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  g_scene->draw (g_camera->getViewMatrix (), g_camera->getProjectionMatrix ());

  glfwSwapBuffers (window);
}

/******************************************************************/

void
recordKeys (GLFWwindow* window, int key, int scanCode, int action,
            int modifiers)
{
  // Exit if ESC is pressed.
  if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
  {
    glfwSetWindowShouldClose (window, GL_TRUE);
    return;
  }

  if (action == GLFW_PRESS)
  {
    if (key == GLFW_KEY_P)
    {
      g_camera->setProjectionSymmetricPerspective (
        g_verticalFov, g_aspectRatio, SYMMETRIC_NEAR_Z, SYMMETRIC_FAR_Z);
      return;
    }
    else if (key == GLFW_KEY_LEFT_BRACKET)
    {
      g_camera->setProjectionAsymmetricPerspective (-7.0, 5.0, -5.0, 3.0, 5.0,
                                                    40.0);
      return;
    }
    else if (key == GLFW_KEY_O)
    {
      g_camera->setProjectionOrthographic (-20.0, 20.0, -15.0, 15.0, 0.01,
                                           40.0);
      return;
    }

    if (key == GLFW_KEY_MINUS || key == GLFW_KEY_KP_SUBTRACT)
    {
      g_scene->activatePreviousMesh ();
      return;
    }
    else if (key == GLFW_KEY_EQUAL || key == GLFW_KEY_KP_ADD)
    {
      g_scene->activateNextMesh ();
      return;
    }
  }

  if (action == GLFW_PRESS || action == GLFW_REPEAT)
  {
    g_keyBuffer.setKeyDown (key);
  }
  else if (action == GLFW_RELEASE)
  {
    g_keyBuffer.setKeyUp (key);
  }
}

/******************************************************************/

void
recordCursorPosition (GLFWwindow* window, double xPos, double yPos)
{
  double deltaX = xPos - g_mouseBuffer.getX ();
  double deltaY = yPos - g_mouseBuffer.getY ();

  g_mouseBuffer.setPosition (xPos, yPos);

  const float SENSITIVITY = 0.5f;

  if (g_mouseBuffer.getLeftButton ())
  {
    if (deltaX != 0.0f)
    {
      g_camera->yaw (-deltaX * SENSITIVITY);
    }
    if (deltaY != 0.0f)
    {
      g_camera->pitch (-deltaY * SENSITIVITY);
    }
  }
  else if (g_mouseBuffer.getRightButton ())
  {
    if (deltaX != 0.0f)
    {
      g_camera->roll (-deltaX * SENSITIVITY);
    }
  }
}

/******************************************************************/

void
recordMouseButton (GLFWwindow* window, int button, int action, int modifiers)
{
  if (button == GLFW_MOUSE_BUTTON_LEFT)
  {
    g_mouseBuffer.setLeftButton (action == GLFW_PRESS);
  }
  else if (button == GLFW_MOUSE_BUTTON_RIGHT)
  {
    g_mouseBuffer.setRightButton (action == GLFW_PRESS);
  }
}

/******************************************************************/

void
recordScroll (GLFWwindow* window, double xOffset, double yOffset)
{
  // Horizontal scrolling is ignored.
  if (yOffset == 0.0)
  {
    return;
  }

  const double MIN_FOV = 1.0;
  const double MAX_FOV = 120.0;
  const double ZOOM_STEP = 1.0;

  // Scrolling up (positive) zooms in (smaller FOV); scrolling down zooms out.
  g_verticalFov -= yOffset * ZOOM_STEP;
  if (g_verticalFov < MIN_FOV)
  {
    g_verticalFov = MIN_FOV;
  }
  else if (g_verticalFov > MAX_FOV)
  {
    g_verticalFov = MAX_FOV;
  }

  // Scrolling always switches to (or stays in) symmetric perspective.
  g_camera->setProjectionSymmetricPerspective (
    g_verticalFov, g_aspectRatio, SYMMETRIC_NEAR_Z, SYMMETRIC_FAR_Z);
}

/******************************************************************/

void
processKeys ()
{
  const float MOVEMENT_DELTA = 0.05f;
  const float ROTATION_DELTA = 1.0f;
  const float SCALE_UP = 1.01f;
  const float SCALE_DOWN = 1.0f / 1.01f;

  // Camera Movement Keys
  if (g_keyBuffer.isKeyDown (GLFW_KEY_W))
  {
    g_camera->moveBack (-MOVEMENT_DELTA);
  }
  if (g_keyBuffer.isKeyDown (GLFW_KEY_S))
  {
    g_camera->moveBack (MOVEMENT_DELTA);
  }
  if (g_keyBuffer.isKeyDown (GLFW_KEY_A))
  {
    g_camera->moveRight (-MOVEMENT_DELTA);
  }
  if (g_keyBuffer.isKeyDown (GLFW_KEY_D))
  {
    g_camera->moveRight (MOVEMENT_DELTA);
  }
  if (g_keyBuffer.isKeyDown (GLFW_KEY_C))
  {
    g_camera->moveUp (-MOVEMENT_DELTA);
  }
  if (g_keyBuffer.isKeyDown (GLFW_KEY_F))
  {
    g_camera->moveUp (MOVEMENT_DELTA);
  }
  if (g_keyBuffer.isKeyDown (GLFW_KEY_R))
  {
    g_camera->resetPose ();
  }

  Mesh* activeMesh = g_scene->getActiveMesh ();
  if (activeMesh != nullptr)
  {
    if (g_keyBuffer.isKeyDown (GLFW_KEY_J))
    {
      activeMesh->yaw (ROTATION_DELTA);
    }
    if (g_keyBuffer.isKeyDown (GLFW_KEY_L))
    {
      activeMesh->yaw (-ROTATION_DELTA);
    }

    if (g_keyBuffer.isKeyDown (GLFW_KEY_I))
    {
      activeMesh->pitch (ROTATION_DELTA);
    }
    if (g_keyBuffer.isKeyDown (GLFW_KEY_K))
    {
      activeMesh->pitch (-ROTATION_DELTA);
    }

    if (g_keyBuffer.isKeyDown (GLFW_KEY_N))
    {
      activeMesh->roll (ROTATION_DELTA);
    }
    if (g_keyBuffer.isKeyDown (GLFW_KEY_M))
    {
      activeMesh->roll (-ROTATION_DELTA);
    }

    if (g_keyBuffer.isKeyDown (GLFW_KEY_1))
    {
      activeMesh->moveRight (MOVEMENT_DELTA);
    }
    if (g_keyBuffer.isKeyDown (GLFW_KEY_2))
    {
      activeMesh->moveRight (-MOVEMENT_DELTA);
    }

    if (g_keyBuffer.isKeyDown (GLFW_KEY_3))
    {
      activeMesh->moveUp (MOVEMENT_DELTA);
    }
    if (g_keyBuffer.isKeyDown (GLFW_KEY_4))
    {
      activeMesh->moveUp (-MOVEMENT_DELTA);
    }

    if (g_keyBuffer.isKeyDown (GLFW_KEY_5))
    {
      activeMesh->moveBack (MOVEMENT_DELTA);
    }
    if (g_keyBuffer.isKeyDown (GLFW_KEY_6))
    {
      activeMesh->moveBack (-MOVEMENT_DELTA);
    }

    if (g_keyBuffer.isKeyDown (GLFW_KEY_7))
    {
      activeMesh->scaleLocal (SCALE_UP);
    }
    if (g_keyBuffer.isKeyDown (GLFW_KEY_8))
    {
      activeMesh->scaleLocal (SCALE_DOWN);
    }
  }
}

/******************************************************************/

void
releaseGlResources ()
{
  delete g_scene;

  delete g_camera;
  delete g_shaderProgramColors;
  delete g_shaderProgramNormals;
  delete g_context;
}

/******************************************************************/

void
outputGlfwError (int error, const char* description)
{
  fprintf (stderr, "GLFW error: %s, code %d\n", description, error);
}

/******************************************************************/