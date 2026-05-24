#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <string>

/* App metadata */
#define VERSION_NUMBER_MAJOR 0
#define VERSION_NUMBER_MINOR 1

/* Constants */
#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

/* App state members */
typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *texture;
} AppState;

// Runs once at beginnning of program
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
  // Set app metadata
  std::string version = std::to_string(VERSION_NUMBER_MAJOR) + "." + std::to_string(VERSION_NUMBER_MINOR);
  if (!SDL_SetAppMetadata("Farms Race", version.c_str(), "com.perry-deguzman.FarmsRace")) {
    return SDL_APP_FAILURE;
  }

  // Initialize video subsystem
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Failed to initialize video subsystem: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  // Initialize app state
  AppState *as = (AppState *)SDL_calloc(1, sizeof(AppState));
  if (!as) {
    SDL_Log("Failed to initialize app state: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  *appstate = as;

  // Create window and default renderer
  if (!SDL_CreateWindowAndRenderer("Farms Race", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &as->window, &as->renderer)) {
    SDL_Log("Failed to create window: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  // Set device-independent resolution and presentation mode for rendering
  SDL_SetRenderLogicalPresentation(as->renderer, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

  // Load surface
  std::string jpg_relative_path = "images/image1.jpg";
  std::string jpg_full_path = SDL_GetBasePath();
  jpg_full_path.append(jpg_relative_path);
  SDL_Surface *surface = SDL_LoadJPG(jpg_full_path.c_str());
  if (!surface) {
    SDL_Log("Failed to create surface: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  // Copy surface to texture
  as->texture = SDL_CreateTextureFromSurface(as->renderer, surface);
  SDL_DestroySurface(surface);
  return SDL_APP_CONTINUE;
}

// Runs when a new event occurs, e.g., button press, mouse click, etc.
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  if (event->type == SDL_EVENT_QUIT) { // End program
    return SDL_APP_SUCCESS;
  }

  return SDL_APP_CONTINUE;
}

// Runs once per frame, heartbeat of program
SDL_AppResult SDL_AppIterate(void *appstate) {
  AppState *as = (AppState *)appstate; // Load appstate

  // Render texture
  SDL_RenderTexture(as->renderer, as->texture, NULL, NULL);

  // Present window
  SDL_RenderPresent(as->renderer);

  return SDL_APP_CONTINUE;
}

// Runs once at shutdown
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
  AppState *as = (AppState *)appstate; // Load appstate

  // Clean up texture, SDL will handle window and renderer
  SDL_DestroyTexture(as->texture);
}
