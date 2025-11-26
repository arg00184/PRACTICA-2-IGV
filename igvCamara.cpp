#include <math.h>
#include "igvCamara.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Métodos constructores

/**
 * Constructor parametrizado
 * @param _tipo Tipo de cámara (IGV_PARALELA, IGV_FRUSTUM o IGV_PERSPECTIVA)
 * @param _P0 Posición de la cámara (punto de visión)
 * @param _r Punto al que mira la cámara (punto de referencia)
 * @param _V Vector que indica la vertical
 * @pre Se asume que todos los parámetros tienen valores válidos
 * @post Los atributos de la nueva cámara serán iguales a los parámetros que se
 *       le pasan
 */
igvCamara::igvCamara ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
   , igvPunto3D _V ): P0 ( _P0 ), r ( _r ), V ( _V )
                      , tipo ( _tipo )
{ }

// Métodos públicos
/**
 * Define la posición de la cámara
 * @param _P0 Posición de la cámara (punto de visión)
 * @param _r Punto al que mira la cámara (punto de referencia)
 * @param _V Vector que indica la vertical
 * @pre Se asume que todos los parámetros tienen valores válidos
 * @post Los atributos de la cámara cambian a los valores pasados como parámetro
 */
void igvCamara::set ( igvPunto3D _P0, igvPunto3D _r, igvPunto3D _V )
{  P0 = _P0;
   r  = _r;
   V  = _V;
}

/**
 * Define una cámara de tipo paralela o frustum
 * @param _tipo Tipo de la cámara (IGV_PARALELA o IGV_FRUSTUM)
 * @param _P0 Posición de la cámara
 * @param _r Punto al que mira la cámara
 * @param _V Vector que indica la vertical
 * @param _xwmin Coordenada X mínima del frustum
 * @param _xwmax Coordenada X máxima del frustum
 * @param _ywmin Coordenada Y mínima del frustum
 * @param _ywmax Coordenada Y máxima del frustum
 * @param _znear Distancia de la cámara al plano Z near
 * @param _zfar Distancia de la cámara al plano Z far
 * @pre Se asume que todos los parámetros tienen valores válidos
 * @post Los atributos de la cámara cambian a los valores pasados como parámetro
 */
void igvCamara::set ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
   , igvPunto3D _V, double _xwmin, double _xwmax, double _ywmin
   , double _ywmax, double _znear, double _zfar )
{  tipo = _tipo;

   P0 = _P0;
   r  = _r;
   V  = _V;

   xwmin = _xwmin;
   xwmax = _xwmax;
   ywmin = _ywmin;
   ywmax = _ywmax;
   znear = _znear;
   zfar  = _zfar;
}

/**
 * Define una cámara de tipo perspectiva
 * @param _tipo Tipo de la cámara (IGV_PERSPECTIVA)
 * @param _P0 Posición de la cámara
 * @param _r Punto al que mira la cámara
 * @param _V Vector que indica la vertical
 * @param _angulo Ángulo de apertura
 * @param _raspecto Razón de aspecto
 * @param _znear Distancia de la cámara al plano Z near
 * @param _zfar Distancia de la cámara al plano Z far
 * @pre Se asume que todos los parámetros tienen valores válidos
 * @post Los atributos de la cámara cambian a los valores que se pasan como
 *       parámetros
 */
void igvCamara::set ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
   , igvPunto3D _V, double _angulo, double _raspecto
   , double _znear, double _zfar )
{  tipo = _tipo;

   P0 = _P0;
   r  = _r;
   V  = _V;

   angulo   = _angulo;
   raspecto = _raspecto;
   znear    = _znear;
   zfar     = _zfar;
}

/**
 * Cambia el tipo de cámara
 * @param nuevoTipo Nuevo tipo de cámara
 */
void igvCamara::set ( tipoCamara nuevoTipo )
{
   tipo = nuevoTipo;
}

/**
 * Aplica a los objetos de la escena la transformación de visión y la
 * transformación de proyección asociadas a los parámetros de la cámara
 */
void igvCamara::aplicar ( void )
{  glMatrixMode ( GL_PROJECTION );
   glLoadIdentity ();

   if ( tipo == IGV_PARALELA )
   {  glOrtho ( xwmin, xwmax, ywmin, ywmax, znear, zfar );
   }
   if ( tipo == IGV_FRUSTUM )
   {  glFrustum ( xwmin, xwmax, ywmin, ywmax, znear, zfar );
   }
   if ( tipo == IGV_PERSPECTIVA )
   {  gluPerspective ( angulo, raspecto, znear, zfar );
   }

   glMatrixMode ( GL_MODELVIEW );
   glLoadIdentity ();
   gluLookAt ( P0[X], P0[Y], P0[Z], r[X], r[Y], r[Z], V[X], V[Y], V[Z] );
}

/**
 * Realiza un zoom sobre la cámara
 * @param factor Factor (en tanto por 100) que se aplica al zoom. Si el valor es
 *        positivo, se aumenta el zoom. Si es negativo, se reduce.
 * @pre Se asume que el parámetro tiene un valor válido
 */
void igvCamara::zoom ( double factor )
{
   if ( tipo == IGV_PARALELA )
   {
      double cambio = factor / 100.0;
      xwmin += cambio;
      xwmax -= cambio;
      ywmin += cambio;
      ywmax -= cambio;

      // Evitar que se invierta la cámara
      if ( xwmax <= xwmin ) {
         xwmin -= cambio;
         xwmax += cambio;
      }
      if ( ywmax <= ywmin ) {
         ywmin -= cambio;
         ywmax += cambio;
      }
   }
   else if ( tipo == IGV_PERSPECTIVA )
   {
      angulo -= factor / 10.0;
      if ( angulo < 10.0 ) angulo = 10.0;
      if ( angulo > 120.0 ) angulo = 120.0;
   }
}

/**
 * Activa/desactiva el modo de movimiento de cámara
 */
void igvCamara::activarMovimiento ()
{
   movimientoActivo = !movimientoActivo;
}

/**
 * Consulta si el movimiento está activo
 * @return true si el movimiento está activo, false en caso contrario
 */
bool igvCamara::getMovimientoActivo () const
{
   return movimientoActivo;
}

/**
 * Órbita alrededor del punto de referencia
 * @param angulo Ángulo en grados para orbitar
 */
void igvCamara::orbita ( double angulo )
{
   double radianes = angulo * M_PI / 180.0;

   // Vector desde r hasta P0
   double dx = P0[X] - r[X];
   double dy = P0[Y] - r[Y];
   double dz = P0[Z] - r[Z];

   // Rotar alrededor del eje Y
   double nuevo_x = dx * cos ( radianes ) + dz * sin ( radianes );
   double nuevo_z = -dx * sin ( radianes ) + dz * cos ( radianes );

   P0[X] = r[X] + nuevo_x;
   P0[Z] = r[Z] + nuevo_z;
}

/**
 * Movimiento de cabeceo (arriba/abajo)
 * @param angulo Ángulo en grados para el cabeceo
 */
void igvCamara::cabeceo ( double angulo )
{
   double radianes = angulo * M_PI / 180.0;

   // Vector desde r hasta P0
   double dx = P0[X] - r[X];
   double dy = P0[Y] - r[Y];
   double dz = P0[Z] - r[Z];

   // Calcular distancia horizontal
   double dist_horizontal = sqrt ( dx * dx + dz * dz );

   if ( dist_horizontal < 0.001 ) return; // Evitar división por cero

   // Rotar en el plano vertical
   double nuevo_y = dy * cos ( radianes ) - dist_horizontal * sin ( radianes );
   double nueva_dist = dy * sin ( radianes ) + dist_horizontal * cos ( radianes );

   // Mantener proporción en x y z
   double factor = nueva_dist / dist_horizontal;

   P0[X] = r[X] + dx * factor;
   P0[Y] = r[Y] + nuevo_y;
   P0[Z] = r[Z] + dz * factor;
}

/**
 * Desplazar la cámara hacia adelante/atrás
 * @param distancia Distancia a desplazar (positiva adelante, negativa atrás)
 */
void igvCamara::desplazarAdelante ( double distancia )
{
   // Vector dirección (normalizado)
   double dx = r[X] - P0[X];
   double dy = r[Y] - P0[Y];
   double dz = r[Z] - P0[Z];

   double longitud = sqrt ( dx * dx + dy * dy + dz * dz );

   if ( longitud < 0.001 ) return; // Evitar división por cero

   dx /= longitud;
   dy /= longitud;
   dz /= longitud;

   // Mover ambos puntos
   P0[X] += dx * distancia;
   P0[Y] += dy * distancia;
   P0[Z] += dz * distancia;

   r[X] += dx * distancia;
   r[Y] += dy * distancia;
   r[Z] += dz * distancia;
}

/**
 * Obtiene el tipo de cámara actual
 * @return El tipo de cámara
 */
tipoCamara igvCamara::getTipo () const
{
   return tipo;
}

/**
 * Aplica viewport para multi-vista
 * @param vista Índice de la vista (0-3)
 * @param ancho Ancho total de la ventana
 * @param alto Alto total de la ventana
 */
void igvCamara::aplicarViewport ( int vista, int ancho, int alto )
{
   int mitadAncho = ancho / 2;
   int mitadAlto = alto / 2;

   // Guardar estado actual
   igvPunto3D P0_original = P0;
   igvPunto3D r_original = r;
   igvPunto3D V_original = V;

   switch ( vista )
   {
      case 0: // Vista superior izquierda - Perspectiva normal
         glViewport ( 0, mitadAlto, mitadAncho, mitadAlto );
         break;
      case 1: // Vista superior derecha - Vista superior (planta)
         glViewport ( mitadAncho, mitadAlto, mitadAncho, mitadAlto );
         P0 = igvPunto3D ( 0, 10, 0 );
         r = igvPunto3D ( 0, 0, 0 );
         V = igvPunto3D ( 0, 0, -1 );
         break;
      case 2: // Vista inferior izquierda - Vista frontal (alzado)
         glViewport ( 0, 0, mitadAncho, mitadAlto );
         P0 = igvPunto3D ( 0, 0, 10 );
         r = igvPunto3D ( 0, 0, 0 );
         V = igvPunto3D ( 0, 1, 0 );
         break;
      case 3: // Vista inferior derecha - Vista lateral (perfil)
         glViewport ( mitadAncho, 0, mitadAncho, mitadAlto );
         P0 = igvPunto3D ( 10, 0, 0 );
         r = igvPunto3D ( 0, 0, 0 );
         V = igvPunto3D ( 0, 1, 0 );
         break;
   }

   aplicar ();

   // Restaurar estado
   P0 = P0_original;
   r = r_original;
   V = V_original;
}