#ifndef __IGVCAMARA
#define __IGVCAMARA

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/glut.h>
#endif   // defined(__APPLE__) && defined(__MACH__)

#include "igvPunto3D.h"

/**
 * Etiquetas para los diferentes tipos de cámara
 */
enum tipoCamara
{  IGV_PARALELA   ///< Proyección paralela
   , IGV_FRUSTUM   ///< Proyección en perspectiva usando OpenGL
   , IGV_PERSPECTIVA   ///< Proyección en perspectiva usando GLU
};

/**
 * Los objetos de esta clase representan cámaras de visualización en la aplicación
 */
class igvCamara
{  private:
      // atributos
      tipoCamara tipo = IGV_PARALELA;  ///< Tipo de la cámara
      bool movimientoActivo = false;   ///< Indica si el movimiento de cámara está activo

      // ventana de visión: parámetros proyección paralela y frustum
      GLdouble xwmin = -3    ///< Coordenada X mínima del frustum/proyección paralela
               , xwmax = 3   ///< Coordenada X máxima del frustum/proyección paralela
               , ywmin = -3   ///< Coordenada Y mínima del frustum/proyección paralela
               , ywmax = 3   ///< Coordenada Y máxima del frustum/proyección paralela
               ;

      // ventana de visión: parámetros proyección perspectiva
      GLdouble angulo = 60   ///< Ángulo de apertura (proyección perspectiva)
               , raspecto = 1   ///< Razón de aspecto (proyección perspectiva)
               ;

      // distancias de planos cercano y lejano
      GLdouble znear = 1    ///< Distancia de la cámara al plano Z near
               , zfar = 200 ///< Distancia de la cámara al plano Z far
               ;

      // punto de visión
      igvPunto3D P0 = { 3, 2, 4 };   ///< Posición de la cámara

      // punto de referencia de visión
      igvPunto3D r = { 0, 0, 0 };   ///< Punto al que mira la cámara

      // vector arriba
      igvPunto3D V = { 0, 1, 0 };   ///< Vector que indica la vertical

   public:
      // Constructores por defecto y destructor
      /// Constructor por defecto
      igvCamara () = default;

      /// Destructor
      ~igvCamara () = default;

      // Otros constructores
      igvCamara ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r, igvPunto3D _V );

      // Métodos de configuración
      void set ( igvPunto3D _P0, igvPunto3D _r, igvPunto3D _V );

      void set ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r, igvPunto3D _V
                 , double _xwmin, double _xwmax, double _ywmin
                 , double _ywmax, double _znear, double _zfar );

      void set ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r, igvPunto3D _V
                 , double _angulo, double _raspecto, double _znear, double _zfar );

      void set ( tipoCamara nuevoTipo );

      // Métodos de visualización
      void aplicar ( void );
      void aplicarViewport ( int vista, int ancho, int alto );

      // Métodos de movimiento
      void zoom ( double factor );
      void orbita ( double angulo );
      void cabeceo ( double angulo );
      void desplazarAdelante ( double distancia );
      void activarMovimiento ();

      // Métodos de consulta
      bool getMovimientoActivo () const;
      tipoCamara getTipo () const;
};

#endif   // __IGVCAMARA