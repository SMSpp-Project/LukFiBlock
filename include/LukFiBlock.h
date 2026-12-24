/*--------------------------------------------------------------------------*/
/*--------------------------- File LukFiBlock.h ----------------------------*/
/*--------------------------------------------------------------------------*/
/** @file
 * Header file for the *concrete* class LukFiBlock, which implements the
 * Block concept [see Block.h] for a very simple "flat" problem having
 * a nonsmooth objective function and no constraints.
 *
 * \author Antonio Frangioni \n
 *         Dipartimento di Informatica \n
 *         Universita' di Pisa \n
 *
 * \author Enrico Gorgone \n
 *         Dipartimento di Informatica \n
 *         Universita' di Pisa \n
 *
 * \copyright &copy; by Antonio Frangioni
 */
/*--------------------------------------------------------------------------*/
/*----------------------------- DEFINITIONS --------------------------------*/
/*--------------------------------------------------------------------------*/

#ifndef __LukFiBlock
 #define __LukFiBlock
                      /* self-identification: #endif at the end of the file */

/*--------------------------------------------------------------------------*/
/*------------------------------ INCLUDES ----------------------------------*/
/*--------------------------------------------------------------------------*/

#include "Block.h"
#include "C05Function.h"
//#include "ColVariable.h"
#include "FRowConstraint.h"
#include "FRealObjective.h"
#include "OneVarConstraint.h"
//#include "Configuration.h"

#include <random>

/*--------------------------------------------------------------------------*/
/*--------------------------- NAMESPACE ------------------------------------*/
/*--------------------------------------------------------------------------*/

/// namespace for the Structured Modeling System++ (SMS++)
namespace SMSpp_di_unipi_it
{
/*--------------------------------------------------------------------------*/
/*-------------------------- CLASS LukFiBlock ------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------- GENERAL NOTES --------------------------------*/
/*--------------------------------------------------------------------------*/
 /// a Block with one of the classical test functions of nonsmooth optimization
 /** A LukFiBlock is the unconstrained minimization of one of 26 test
  * functions of nonsmooth (and in part nonconvex) optimization: the
  * functions 1 to 22 are among those of [L. Luksan, J. Vlcek, "Test
  * Problems for Nonsmooth Unconstrained and Linearly Constrained
  * Optimization", Technical Report V-798, Institute of Computer Science,
  * Academy of Sciences of the Czech Republic, Prague, 2000], and the set is
  * described in [A. Astorino, A. Frangioni, M. Gaudioso, E. Gorgone,
  * "Piecewise-quadratic approximations in convex numerical optimization",
  * SIAM Journal on Optimization 21(4), 1418-1438, 2011,
  * doi:10.1137/100817930]. Its
  * abstract representation is one ColVariable per variable, with no
  * constraint, and an FRealObjective whose Function is a LukFiFunction, a
  * C05Function that computes the value and a subgradient (a gradient where
  * the function is differentiable) of the chosen function.
  *
  * The function is chosen by its number \f$ F \in \{ 1 , \ldots , 26 \}
  * \f$, the first datum of load() and the dimension name_f of
  * deserialize(); the number of variables \f$ n \f$ is the second datum, but
  * it is fixed by the function for all but smooth, AbsVal and MaxQR, which
  * take it as given. With \f$ x \in \mathbb{R}^n \f$ (indices from 1), the
  * functions are the following, each with its \f$ n \f$, whether it is
  * convex, and its optimal value \f$ f^* \f$:
  *
  * 1. Rosenbrock (\f$ n = 2 \f$, nonconvex, \f$ f^* = 0 \f$):
  *    \f$ 100 ( x_2 - x_1^2 )^2 + ( 1 - x_1 )^2 \f$;
  * 2. Crescent (\f$ n = 2 \f$, nonconvex, \f$ f^* = 0 \f$):
  *    \f$ \max\{ x_1^2 + ( x_2 - 1 )^2 + x_2 - 1 \,,\,
  *    - x_1^2 - ( x_2 - 1 )^2 + x_2 + 1 \} \f$;
  * 3. CB2 of Charalambous and Bandler (\f$ n = 2 \f$, convex,
  *    \f$ f^* = 1.9522245 \f$): \f$ \max\{ x_1^2 + x_2^4 \,,\,
  *    ( 2 - x_1 )^2 + ( 2 - x_2 )^2 \,,\, 2 e^{x_2 - x_1} \} \f$;
  * 4. CB3 of Charalambous and Bandler (\f$ n = 2 \f$, convex,
  *    \f$ f^* = 2 \f$): as CB2 with \f$ x_1^4 + x_2^2 \f$ as first term;
  * 5. DEM of Demyanov and Malozemov (\f$ n = 2 \f$, convex,
  *    \f$ f^* = -3 \f$): \f$ \max\{ 5 x_1 + x_2 \,,\, - 5 x_1 + x_2
  *    \,,\, x_1^2 + x_2^2 + 4 x_2 \} \f$;
  * 6. QL (\f$ n = 2 \f$, convex, \f$ f^* = 7.2 \f$): with
  *    \f$ q = x_1^2 + x_2^2 \f$, \f$ \max\{ q \,,\, q + 10 ( 4 - 4 x_1 - x_2 )
  *    \,,\, q + 10 ( 6 - x_1 - 2 x_2 ) \} \f$;
  * 7. LQ (\f$ n = 2 \f$, convex, \f$ f^* = - \sqrt{2} \f$):
  *    \f$ \max\{ - x_1 - x_2 \,,\, - x_1 - x_2 + x_1^2 + x_2^2 - 1 \} \f$;
  * 8. Mifflin1 (\f$ n = 2 \f$, convex, \f$ f^* = -1 \f$):
  *    \f$ - x_1 + 20 \max\{ x_1^2 + x_2^2 - 1 \,,\, 0 \} \f$;
  * 9. Mifflin2 (\f$ n = 2 \f$, nonconvex, \f$ f^* = -1 \f$):
  *    \f$ - x_1 + 2 ( x_1^2 + x_2^2 - 1 ) + 1.75 | x_1^2 + x_2^2 - 1 | \f$;
  * 10. Wolfe (\f$ n = 2 \f$, convex, \f$ f^* = -8 \f$):
  *    \f$ 5 \sqrt{ 9 x_1^2 + 16 x_2^2 } \f$ if \f$ x_1 \geq | x_2 | \f$,
  *    \f$ 9 x_1 + 16 | x_2 | \f$ if \f$ 0 < x_1 < | x_2 | \f$, and
  *    \f$ 9 x_1 + 16 | x_2 | - x_1^9 \f$ if \f$ x_1 \leq 0 \f$;
  * 11. Rosen-Suzuki (\f$ n = 4 \f$, convex, \f$ f^* = -44 \f$):
  *    \f$ \max\{ f_0 \,,\, f_0 + 10 g_1 \,,\, f_0 + 10 g_2 \,,\,
  *    f_0 + 10 g_3 \} \f$ with
  *    \f$ f_0 = x_1^2 + x_2^2 + 2 x_3^2 + x_4^2 - 5 x_1 - 5 x_2 - 21 x_3
  *    + 7 x_4 \f$,
  *    \f$ g_1 = x_1^2 + x_2^2 + x_3^2 + x_4^2 + x_1 - x_2 + x_3 - x_4 - 8
  *    \f$, \f$ g_2 = x_1^2 + 2 x_2^2 + x_3^2 + 2 x_4^2 - x_1 - x_4 - 10 \f$
  *    and \f$ g_3 = x_1^2 + x_2^2 + x_3^2 + 2 x_1 - x_2 - x_4 - 5 \f$;
  * 12. Shor (\f$ n = 5 \f$, convex, \f$ f^* = 22.600162 \f$):
  *    \f$ \max_{i = 1}^{10} b_i \sum_{j = 1}^5 ( x_j - a_{ij} )^2 \f$;
  * 13. Maxquad (\f$ n = 10 \f$, convex, \f$ f^* = -0.8414083 \f$):
  *    \f$ \max_{i = 1}^5 x^\top A^i x - ( b^i )^\top x \f$, with
  *    \f$ A^i_{jk} = A^i_{kj} = e^{j / k} \cos( j k ) \sin( i ) \f$ for
  *    \f$ j < k \f$, \f$ A^i_{jj} = ( j / 10 ) | \sin( i ) |
  *    + \sum_{k \neq j} | A^i_{jk} | \f$ and
  *    \f$ b^i_j = e^{j / i} \sin( i j ) \f$;
  * 14. Maxq (\f$ n = 20 \f$, convex, \f$ f^* = 0 \f$):
  *    \f$ \max_i x_i^2 \f$;
  * 15. Maxl (\f$ n = 20 \f$, convex, \f$ f^* = 0 \f$):
  *    \f$ \max_i | x_i | \f$;
  * 16. TR48 (\f$ n = 48 \f$, convex, \f$ f^* = -638565 \f$):
  *    \f$ \sum_{j = 1}^{48} d_j \max_{i = 1}^{48} ( x_i - a_{ij} ) -
  *    \sum_{i = 1}^{48} s_i x_i \f$;
  * 17. Colville1 (\f$ n = 5 \f$, nonconvex, \f$ f^* = -32.348679 \f$):
  *    \f$ e^\top x + \sum_{j = 1}^5 d_j x_j^3 + x^\top C x + 50 \max\{ 0
  *    \,,\, \max_{i = 1}^{10} ( b_i - a_i^\top x ) \} \f$;
  * 18. HS78 (\f$ n = 5 \f$, nonconvex, \f$ f^* = -2.9197004 \f$):
  *    \f$ x_1 x_2 x_3 x_4 x_5 + 10 ( | \sum_i x_i^2 - 10 | +
  *    | x_2 x_3 - 5 x_4 x_5 | + | x_1^3 + x_2^3 + 1 | ) \f$;
  * 19. Gill (\f$ n = 10 \f$, nonconvex, \f$ f^* = 9.7857 \f$):
  *    \f$ \max\{ f_1 , f_2 , f_3 \} \f$ with
  *    \f$ f_1 = \sum_i ( x_i - 1 )^2 + 10^{-3} ( x_i^2 - 1/4 )^2 \f$,
  *    \f$ f_2 = x_1^2 + ( x_2 - x_1^2 - 1 )^2 + \sum_{i = 1}^{29} r_i^2 \f$,
  *    \f$ r_i = \sum_{j = 1}^n ( j - 1 ) x_j t_i^{j - 2} -
  *    ( \sum_{j = 1}^n x_j t_i^{j - 1} )^2 - 1 \f$,
  *    \f$ t_i = i / 29 \f$, and \f$ f_3 = \sum_{i = 2}^n 100 ( x_i -
  *    x_{i - 1}^2 )^2 + ( 1 - x_i )^2 \f$;
  * 20. Goffin (\f$ n = 50 \f$, convex, \f$ f^* = 0 \f$):
  *    \f$ 50 \max_i x_i - \sum_i x_i \f$;
  * 21. MXHILB (\f$ n = 50 \f$, convex, \f$ f^* = 0 \f$):
  *    \f$ \max_i | \sum_j x_j / ( i + j - 1 ) | \f$;
  * 22. L1HILB (\f$ n = 50 \f$, convex, \f$ f^* = 0 \f$):
  *    \f$ \sum_i | \sum_j x_j / ( i + j - 1 ) | \f$;
  * 23. smooth (any \f$ n \f$, convex, \f$ f^* = 0 \f$):
  *    \f$ \frac{1}{2} \| x \|_2^2 \f$;
  * 24. AbsVal (any \f$ n \f$, convex, \f$ f^* = 0 \f$):
  *    \f$ \| x \|_1 \f$;
  * 25. MaxQR (any \f$ n \f$, convex, \f$ f^* \f$ depends on the data):
  *    \f$ \max_{j = 1}^m a_j + b_j \| x - c^j \|_2 \f$, with
  *    \f$ m \f$ = intNrCmp [see LukFiFunction] and the data drawn at each
  *    compute() by a std::mt19937 seeded with intseed, \f$ b_j \f$
  *    uniform in \f$ [ 0 , 100 ) \f$ and \f$ a_j \f$ and the entries of
  *    \f$ c^j \f$ uniform in \f$ ( -100 , 100 ] \f$;
  * 26. Lewis (\f$ n = 2 \f$, nonconvex, unbounded below): the
  *    continuous piecewise quadratic function equal to
  *    \f$ x_1^2 - x_2 \f$ for \f$ x_2 \leq 0 \f$, to \f$ x_1^2 + x_2 \f$
  *    for \f$ 0 < x_2 < x_1^2 \f$, to \f$ 3 x_1^2 - x_2 \f$ for
  *    \f$ x_1^2 \leq x_2 \leq 4 x_1^2 \f$ (\f$ x_1 \neq 0 \f$), and to
  *    \f$ - 5 x_1^2 + x_2 \f$ above; since \f$ f( t , 4 t^2 ) = - t^2 \f$
  *    it is unbounded below, and the origin, where \f$ f = 0 \f$, is a
  *    stationary point but not a minimum.
  *
  * The data \f$ a_{ij} \f$, \f$ b_i \f$, \f$ C \f$, \f$ d \f$,
  * \f$ e \f$ and \f$ s \f$ of Shor, TR48 and Colville1 are those of the
  * collections, written in the source. Each function starts from its
  * classical initial point [see SetInitialPoint()]. */

class LukFiBlock : public Block {

/*--------------------------------------------------------------------------*/
/*----------------------- PUBLIC PART OF THE CLASS -------------------------*/
/*--------------------------------------------------------------------------*/

public:

/*--------------------------------------------------------------------------*/
/*---------------------------- PUBLIC TYPES --------------------------------*/
/*--------------------------------------------------------------------------*/

 typedef std::vector< double > DblRow;

 typedef std::vector< DblRow > DblMat;

/*--------------------------------------------------------------------------*/
/*------------------------- CLASS LukFiFunction ----------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------- GENERAL NOTES --------------------------------*/
/*--------------------------------------------------------------------------*/
/// the C05Function of a LukFiBlock
/** The C05Function of the objective of a LukFiBlock: the test function
 * chosen by its number [see LukFiBlock], of which compute() gives the value
 * and a subgradient. Its own parameters are intNrCmp and intseed, both used
 * only by MaxQR [see int_par_type_LukF]. */

class LukFiFunction : public C05Function {

/*--------------------------------------------------------------------------*/
/*----------------------- PUBLIC PART OF THE CLASS -------------------------*/
/*--------------------------------------------------------------------------*/

 public:

/*--------------------------------------------------------------------------*/
/*---------------------- PUBLIC TYPES OF THE CLASS -------------------------*/
/*--------------------------------------------------------------------------*/
/** @name Public Types
 *  @{ */

 typedef std::vector< ColVariable * > v_col_var; ///< a vector of dual_pair

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

 typedef const std::vector< ColVariable * > c_v_col_var;
 ///< a const vector of dual_pair

/*--------------------------------------------------------------------------*/

 typedef std::vector< double > dblVR1;

 typedef std::vector< dblVR1 > dblVR2;

 typedef std::vector< dblVR2 > dblVR3;

/*--------------------------------------------------------------------------*/
 /// virtualized concrete iterator
 /** A concrete class deriving from ThinVarDepInterface::v_iterator and
  * implementing the concrete iterator for "sifting through" the "active"
  * Variable of a LukFiFunction. */

 class v_iterator : public ThinVarDepInterface::v_iterator
  {
   public:

   v_iterator( v_col_var::iterator itr ) : itr_( itr ) { }
   virtual v_iterator * clone( void ) override {
    return( new v_iterator( itr_ ) );
    }

   virtual void operator++( void ) override final { (itr_)++; }
   virtual reference operator*( void ) const override final {
    return( *(*itr_) );
    }
   virtual pointer operator->( void ) const override final {
    return( *itr_ );
    }
   virtual bool operator==( const ThinVarDepInterface::v_iterator & rhs )
    const override final {
    #ifdef NDEBUG
     auto tmp = static_cast< const LukFiFunction::v_iterator * >( & rhs );
     return( itr_ == tmp->itr_ );
    #else
     auto tmp = dynamic_cast< const LukFiFunction::v_iterator * >( & rhs );
     return( tmp ? itr_ == tmp->itr_ : false );
    #endif
    }
   virtual bool operator!=( const ThinVarDepInterface::v_iterator & rhs )
    const override final {
    #ifdef NDEBUG
     auto tmp = static_cast< const LukFiFunction::v_iterator * >( & rhs );
     return( itr_ != tmp->itr_ );
    #else
     auto tmp = dynamic_cast< const LukFiFunction::v_iterator * >( & rhs );
     return( tmp ? itr_ != tmp->itr_ : false );
    #endif
    }

   private:

   v_col_var::iterator itr_;
   };

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
 /// virtualized concrete const_iterator
 /** A concrete class deriving from ThinVarDepInterface::v_const_iterator and
  * implementing the concrete iterator for sifting through the "active"
  * Variable of a LukFiFunction. */

  class v_const_iterator : public ThinVarDepInterface::v_const_iterator
  {
   public:

   v_const_iterator( v_col_var::const_iterator itr ) : itr_( itr ) { }
   virtual v_const_iterator * clone( void ) override {
    return( new v_const_iterator( itr_ ) );
    }

   virtual void operator++( void ) override final { (itr_)++; }
   virtual reference operator*( void ) const override final {
    return( *(*itr_) );
    }
   virtual pointer operator->( void ) const override final {
    return( *itr_ );
    }
   virtual bool operator==( const ThinVarDepInterface::v_const_iterator & rhs )
    const override final {
    #ifdef NDEBUG
     auto tmp =
       static_cast< const LukFiFunction::v_const_iterator * >( & rhs );
     return( itr_ == tmp->itr_ );
    #else
     auto tmp = dynamic_cast< const LukFiFunction::v_const_iterator * >( & rhs
  								       );
     return( tmp ? itr_ == tmp->itr_ : false );
    #endif
    }
   virtual bool operator!=( const ThinVarDepInterface::v_const_iterator & rhs )
    const override final {
    #ifdef NDEBUG
     auto tmp =
       static_cast< const LukFiFunction::v_const_iterator * >( & rhs );
     return( itr_ != tmp->itr_ );
    #else
     auto tmp =
       dynamic_cast< const LukFiFunction::v_const_iterator * >( & rhs );
     return( tmp ? itr_ != tmp->itr_ : false );
    #endif
    }

   private:

   v_col_var::const_iterator itr_;
   };

/*--------------------------------------------------------------------------*/

  /// the int parameters of LukFiFunction, on top of those of C05Function
  enum int_par_type_LukF {
   intNrCmp = intLastParC05F ,  ///< number of component functions [1]
   /**< The number \f$ m \f$ of the pieces
    * \f$ a_j + b_j \| x - c^j \|_2 \f$ of the function MaxQR (25), the
    * only one that uses it [see LukFiBlock]. */
   intseed ,                    ///< seed of the random data [0]
   /**< The seed of the std::mt19937 that draws the data of MaxQR (25),
    * reseeded at each compute(), so that the same seed gives the same
    * function; the other functions do not use it. */
   intLastParLukF               ///< first new int parameter of derived
                                ///< classes
   };  // end( int_par_type_LukF )

/** @} ---------------------------------------------------------------------*/
/*--------------------- PUBLIC METHODS OF THE CLASS ------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------- CONSTRUCTOR AND DESTRUCTOR -------------------------*/
/*--------------------------------------------------------------------------*/
/** @name Constructor and Destructor
 *  @{ */

/*--------------------------------------------------------------------------*/
  /// constructor of LukFiFunction:
  /** constructor of LukFiFunction. It accepts the name of the function
      and the pointer to the vector of variables. */

 LukFiFunction( int name , v_col_var && vars );

/* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  */

 /// destructor of LukFiFunction: delete the allocated memory.
 /** destructor of LukFiFunction. It deletes delete the subgradient. */

 virtual ~LukFiFunction( void ) { SubG.clear(); };

/*--------------------------------------------------------------------------*/

 void clear( void ) override { };

/**@} ----------------------------------------------------------------------*/
/*-------------------------- OTHER INITIALIZATIONS -------------------------*/
/*--------------------------------------------------------------------------*/
/** @name Other initializations
 *  @{ */

 using C05Function::set_par;  // restore the hidden overloaded methods
 using C05Function::get_int_par;

 /// set a given integer (int) numerical parameter
 /** Sets intNrCmp, intseed [see int_par_type_LukF] and intGPMaxSz of
  * C05Function; the others go to C05Function::set_par(). intGPMaxSz is
  * kept and given back by get_int_par(), as a Solver such as BundleSolver
  * asks for a global pool of at least a given size and then names its
  * linearizations within it, but the pool stores nothing:
  * store_linearization() does nothing and get_linearization_constant()
  * throws for any name but the current point. */

 void set_par( const idx_type par , const int value ) override;

/*--------------------------------------------------------------------------*/
 /** As stated above, the Observer of a LukFiFunction is assumed to be a
  * FRealObjective. */

// ?? void register_Observer( Observer * const observer = nullptr ) override {}

/**@} ----------------------------------------------------------------------*/
/*-------------------- Methods for handling Modification -------------------*/
/*--------------------------------------------------------------------------*/
/** @name Methods for handling Modification
 *  @{ */

 void remove_variable( Index i , c_ModParam issueMod = eModBlck ) override {
  throw( std::logic_error( "variables remotion is not allowed" ) );
  }

/**@} ----------------------------------------------------------------------*/
/*--------- METHODS DESCRIBING THE BEHAVIOR OF THE LukFiFunction -----------*/
/*--------------------------------------------------------------------------*/
/** @name Methods describing the behavior of the LukFiFunction
 *  @{ */

 /// compute the Function

 int compute( bool changedvars = true ) override;

/*--------------------------------------------------------------------------*/
 /// returns the value of the Function{}

 FunctionValue get_value( void ) override { return( FiVal ); }

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
 /// returns true only if this Function is convex
 /** Returns false for the seven nonconvex functions of the list in the
  * comments of LukFiBlock, i.e., Rosenbrock (1), Crescent (2), Mifflin2
  * (9), Colville1 (17), HS78 (18), Gill (19) and Lewis (26), true for all
  * the others. */

 bool is_convex( void ) override {
  switch( NameF ) {
   case( 1 ): case( 2 ): case( 9 ): case( 17 ): case( 18 ): case( 19 ):
   case( 26 ):
    return( false );
   default:
    return( true );
   }
  }

/*--------------------------------------------------------------------------*/
/// retrieve the coefficients (g vector) of a linearization in a vector
/** This method retrieves the vector of coefficients g that is the (largest)
  * part of the linearization with the given name.
  *
  * This implements the virtual function of class C05Function.  */

 void get_linearization_coefficients( FunctionValue * g ,
				      Range range = INFRange ,
				      Index name = Inf< Index >() )
  override final;

/* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  */

/// retrieve the coefficients (g) of a linearization in a sparse vector
/** This method retrieves the sparse vector of coefficients g that is part
  * of a linearization.
  *
  * This implements the virtual function of class C05Function. */

 void get_linearization_coefficients( FunctionValue * g , c_Subset & subset ,
				      bool ordered = false ,
				      Index name = Inf< Index >() )
  override final;

/*--------------------------------------------------------------------------*/

 FunctionValue get_linearization_constant( Index name = Inf< Index >() )
  override final;

/**@} ----------------------------------------------------------------------*/
/*------------------- METHODS FOR HANDLING THE PARAMETERS ------------------*/
/*--------------------------------------------------------------------------*/
/** @name Handling the parameters of the LukFiFunction
 *  @{ */

 idx_type get_num_int_par( void ) const override {
  return( intLastParLukF );
  }

/*--------------------------------------------------------------------------*/

 int get_int_par( idx_type par ) const override;

/*--------------------------------------------------------------------------*/

 idx_type int_par_str2idx( const std::string & name ) const override;

/*--------------------------------------------------------------------------*/

 const std::string & int_par_idx2str( idx_type idx ) const override;

/*--------------------------------------------------------------------------*/

 int get_dflt_int_par( idx_type par ) const override;

/** @} ---------------------------------------------------------------------*/
/*----- METHODS FOR HANDLING "ACTIVE" Variable IN THE LukFiFunction --------*/
/*--------------------------------------------------------------------------*/
/** @name Methods for handling the set of "active" Variable in the
 * LukFiFunction; this is the actual concrete implementation exploiting the
 * vector lag_p of Lagrangian pairs.
 * @{ */

 Index get_num_active_var( void ) const override final {
  return( v_vars.size() );
  }

/*--------------------------------------------------------------------------*/

 Index is_active( const Variable * var ) const override final;

/*--------------------------------------------------------------------------*/

 void map_active( c_Vec_p_Var & vars , Subset & map ,
		  bool ordered = false ) const override final;

/*--------------------------------------------------------------------------*/

 Variable * get_active_var( const Index i ) const override final {
  return( *( v_vars.begin() + i ) );
  }

/*--------------------------------------------------------------------------*/

 v_iterator * v_begin( void ) override final {
  return( new LukFiFunction::v_iterator( v_vars.begin() ) );
  }

/* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  */

 v_const_iterator * v_begin( void ) const override final {
  return( new LukFiFunction::v_const_iterator( v_vars.begin() )  );
  }

/*--------------------------------------------------------------------------*/

 v_iterator * v_end( void ) override final {
  return( new LukFiFunction::v_iterator( v_vars.end() ) );
  }

/* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  */

 v_const_iterator * v_end( void ) const override final {
  return( new LukFiFunction::v_const_iterator( v_vars.end() ) );
  }

/** @} ---------------------------------------------------------------------*/
/*-------------------- PROTECTED PART OF THE CLASS -------------------------*/
/*--------------------------------------------------------------------------*/

 protected:

/*--------------------------------------------------------------------------*/
/*--------------------------- PROTECTED METHODS ----------------------------*/
/*--------------------------------------------------------------------------*/
/** @name Protected methods for inserting and extracting
 *  @{ */

 /// printing the LukFiFunction
 void print( std::ostream & output ) override {}

/** @} ---------------------------------------------------------------------*/
/*--------------------------- PROTECTED FIELDS  ----------------------------*/
/*--------------------------------------------------------------------------*/

 v_col_var v_vars;
 int NameF;       ///< the number of the function [see LukFiBlock]
 Index NrCmp;     ///< number of component functions
 int seed;        ///< seed for random number generation

 dblVR1 bQR;
 dblVR1 aQR;
 dblVR2 cQR;

 Index GPMaxSz;

 std::vector< FunctionValue > SubG;
 double FiVal;

 std::mt19937 rg;  ///< base random generator

/*--------------------------------------------------------------------------*/

 const static std::vector< int > dflt_int_par;
 ///< the (static const) vector of int parameters default values

 const static std::vector< std::string > int_pars_str;
 ///< the (static const) vector of int parameters names

 const static std::map< std::string , idx_type > int_pars_map;
  ///< the (static const) map for int parameters names

/*--------------------------------------------------------------------------*/
/*--------------------- PRIVATE PART OF THE CLASS --------------------------*/
/*--------------------------------------------------------------------------*/

 private:

/*--------------------------------------------------------------------------*/
/*-------------------------- PRIVATE METHODS -------------------------------*/
/*--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------*/
/*---------------------------- PRIVATE FIELDS ------------------------------*/
/*--------------------------------------------------------------------------*/

 };  // end( class( LukFiFunction ) )

/*--------------------------------------------------------------------------*/
/*--------------------- PUBLIC METHODS OF THE CLASS ------------------------*/
/*--------------------------------------------------------------------------*/
/*---------------------------- CONSTRUCTOR ---------------------------------*/
/*--------------------------------------------------------------------------*/
/** @name Constructor and Destructor
 *  @{ */

 /// constructor of LukFiBlock
 /** Constructor of LukFiBlock. It accepts a pointer to the father
  * Block, which can be of any type. */

 LukFiBlock( Block *father = nullptr ) : Block( father ) , AR( 0 ) {}

/*--------------------------------------------------------------------------*/
 /// destructor of LukFiBlock
 /** Destructor of LukFiBlock. . */

 virtual ~LukFiBlock() { f.clear(); }

/** @} ---------------------------------------------------------------------*/
/*-------------------------- OTHER INITIALIZATIONS -------------------------*/
/*--------------------------------------------------------------------------*/
/** @name Other initializations
 *  @{ */

 /// load the LukFiBlock out of an istream
 /** Load the LukFiBlock out of an istream. The format is:
  *
  * - the number \f$ F \in \{ 1 , \ldots , 26 \} \f$ of the function
  *   [see the class];
  * - the number of variables, used only by smooth, AbsVal and MaxQR (the
  *   other functions fix their own);
  * - a ComputeConfig of the LukFiFunction, which sets, e.g., intNrCmp and
  *   intseed of MaxQR [see LukFiFunction::int_par_type_LukF].
  *
  * Since only one format is supported, \p frmt is ignored. */

 void load( std::istream & input , char frmt = 0 ) override;

/*--------------------------------------------------------------------------*/
 /// extends Block::deserialize( netCDF::NcGroup )
 /** Extends Block::deserialize( netCDF::NcGroup ) to the specific format of
  * a LukFiBlock.  */

 void deserialize( const netCDF::NcGroup & group ) override;

/*--------------------------------------------------------------------------*/

 void generate_abstract_variables( Configuration *stvv = nullptr ) override;

/*--------------------------------------------------------------------------*/

 void generate_objective( Configuration *objc = nullptr ) override;

/** @} ---------------------------------------------------------------------*/
/*------------- METHODS FOR PRINTING & SAVING THE LukFiBlock ---------------*/
/*--------------------------------------------------------------------------*/
/** @name Methods for printing & saving the LukFiBlock
 *  @{ */

 /// print the LukFiBlock on an ostream with the given verbosity

 void print( std::ostream & output , char vlvl = 0 ) const override;

/*--------------------------------------------------------------------------*/

 void serialize( netCDF::NcGroup & file ) const override;

/** @} ---------------------------------------------------------------------*/
/*-------------------------------- ACCESSORS -------------------------------*/
/*--------------------------------------------------------------------------*/
/** @name Accessors
 *  @{ */

 std::vector< ColVariable > & get_x( void ) { return( x ); }

/** @} ---------------------------------------------------------------------*/
/*-------------------- PROTECTED PART OF THE CLASS -------------------------*/
/*--------------------------------------------------------------------------*/

 protected:

/*--------------------------------------------------------------------------*/
/*-------------------------- PROTECTED METHODS -----------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------- PROTECTED FIELDS  ----------------------------*/
/*--------------------------------------------------------------------------*/

 std::vector< ColVariable > x;       /// the variables
 FRealObjective f;                   /// the objective function

 int NameF;       ///< the number of the function [see LukFiBlock]
 int NrCmp;       ///< number of component functions
 int seed;        ///< seed for random number generation

 unsigned char AR;   ///< bit-wise coded: what abstract is there

 static constexpr unsigned char HasVar = 1;
 ///< first bit of AR == 1 if the Variable have been constructed
 static constexpr unsigned char HasObj = 2;
 ///< second bit of AR == 1 if the Objective has been constructed

/*--------------------------------------------------------------------------*/
/*--------------------- PRIVATE PART OF THE CLASS --------------------------*/
/*--------------------------------------------------------------------------*/

 private:

/*--------------------------------------------------------------------------*/
/*-------------------------- PRIVATE METHODS -------------------------------*/
/*--------------------------------------------------------------------------*/

 void SetDimension( int n );

 void SetInitialPoint( void );

/*--------------------------------------------------------------------------*/
/*---------------------------- PRIVATE FIELDS ------------------------------*/
/*--------------------------------------------------------------------------*/

 SMSpp_insert_in_factory_h;        // insert it in the Block factory

/*--------------------------------------------------------------------------*/

};  // end( class( LukFiBlock ) )

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

 }  // end( namespace SMSpp_di_unipi_it )

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

#endif  /* LukFiBlock.h included */

/*--------------------------------------------------------------------------*/
/*--------------------- End File LukFiBlock.h ------------------------------*/
/*--------------------------------------------------------------------------*/
